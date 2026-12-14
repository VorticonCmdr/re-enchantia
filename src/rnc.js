// Rob Northen Compression. Both methods interleave control bits with literal
// bytes. Read control units only on demand so the literal cursor stays exact.
const crcTable = Uint16Array.from({ length: 256 }, (_, n) => {
  for (let i = 0; i < 8; i++) n = (n >>> 1) ^ (n & 1 ? 0xa001 : 0)
  return n
})

function crc(bytes) {
  let sum = 0
  for (const byte of bytes) sum = (sum >>> 8) ^ crcTable[(sum ^ byte) & 255]
  return sum
}

export function unpack(bytes) {
  const header = new DataView(bytes.buffer, bytes.byteOffset, 18)
  const method = bytes[3]
  const size = header.getUint32(4)
  const packed = bytes.subarray(18, 18 + header.getUint32(8))
  if (
    header.getUint32(0) >>> 8 !== 0x524e43 ||
    ![1, 2].includes(method) ||
    size > 64000 ||
    packed.length !== header.getUint32(8) ||
    crc(packed) !== header.getUint16(14)
  ) {
    throw Error('Invalid RNC block')
  }
  const out = new Uint8Array(size)
  let src = 0,
    dest = 0,
    buffer = 0,
    left = 0
  function byte() {
    if (src >= packed.length) throw Error('Truncated RNC data')
    return packed[src++]
  }
  function literal(n) {
    if (src + n > packed.length) throw Error('Truncated literal')
    out.set(packed.subarray(src, src + n), dest)
    src += n
    dest += n
  }
  function repeat(distance, count) {
    if (distance > dest || dest + count > size) throw Error('Invalid RNC match')
    while (count-- > 0) {
      out[dest] = out[dest - distance]
      dest++
    }
  }

  if (method === 1) {
    function bits(n) {
      if (left < n) {
        buffer |= (byte() | (byte() << 8)) << left
        left += 16
      }
      const result = buffer & ((1 << n) - 1)
      buffer >>>= n
      left -= n
      return result
    }
    // Canonical Huffman codes. Symbols >= 2 specify the integer bit width.
    function table() {
      const lengths = Array.from({ length: bits(5) }, () => bits(4))
      const lookup = new Map()
      let code = 1
      for (let width = 1; width <= 15; width++) {
        code *= 2
        lengths.forEach((len, symbol) => {
          if (len === width) lookup.set(code++, symbol)
        })
      }
      return () => {
        let key = 1
        while (key < 32768) {
          key = key * 2 + bits(1)
          const s = lookup.get(key)
          if (s !== undefined) return s < 2 ? s : (1 << (s - 1)) + bits(s - 1)
        }
        throw Error('Unknown Huffman code')
      }
    }
    bits(2)
    for (let block = 0; block < bytes[17]; block++) {
      const raw = table(),
        offset = table(),
        length = table()
      for (let n = bits(16); n > 0; n--) {
        literal(raw())
        if (n > 1) repeat(offset() + 1, length() + 2)
      }
    }
  } else {
    function bit() {
      if (!left) {
        buffer = byte()
        left = 8
      }
      return (buffer >> --left) & 1
    }
    function highOffset() {
      if (!bit()) return 0
      const first = bit()
      if (!bit()) return first || 2 + bit()
      const upper = 4 + first * 2 + bit()
      return bit() ? upper : upper * 2 + bit()
    }
    bit()
    bit()
    while (dest < size) {
      if (!bit()) {
        out[dest++] = byte()
        continue
      }
      let length
      if (!bit()) {
        length = 4 + bit()
        if (bit()) length = (length - 1) * 2 + bit()
        if (length === 9) {
          literal(12 + 32 * bit() + 16 * bit() + 8 * bit() + 4 * bit())
          continue
        }
      } else if (!bit()) {
        length = 2
      } else if (!bit()) {
        length = 3
      } else {
        length = byte() + 8
        if (length === 8) {
          if (!bit()) break
          continue
        }
      }
      const high = length === 2 ? 0 : highOffset()
      repeat(256 * high + byte() + 1, length)
    }
  }
  if (dest !== size || crc(out) !== header.getUint16(12)) throw Error('RNC checksum mismatch')
  return out
}
