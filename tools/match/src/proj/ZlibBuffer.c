// BTD5
// MATCH 0x886dcc UncompressBuffer
// MATCH 0x886cac CompressBuffer
// zlib's compress and uncompress, changed to go on while there is output (no start-up code: a file without the game's
// prefix header). The names are ours.
#include "minizip.h"
#include <string.h>

int CompressBuffer(Bytef *dest, uLongf *destLength, const Bytef *source, uInt sourceLength) {
  z_stream stream;
  stream.next_in = (Bytef *)source;
  stream.avail_in = sourceLength;
  uInt space = (uInt)*destLength;
  if (space != *destLength) return Z_BUF_ERROR;
  stream.zalloc = 0;
  stream.zfree = 0;
  stream.opaque = 0;
  int result = deflateInit(&stream, Z_DEFAULT_COMPRESSION);
  if (result != Z_OK) return result;
  int full = 0;
  do {
    stream.next_out = dest;
    stream.avail_out = space;
    result = deflate(&stream, Z_FINISH);
    if (result == Z_STREAM_END) break;
    if (result != Z_OK) {
      deflateEnd(&stream);
      return result;
    }
    ++full;
  } while (stream.avail_out == 0);
  *destLength = stream.total_out;
  result = deflateEnd(&stream);
  if (result != Z_OK) return result;
  return full ? Z_BUF_ERROR : Z_OK;
}

int UncompressBuffer(Bytef *dest, uLongf *destLength, const Bytef *source, uLong sourceLength) {
  z_stream stream;
  stream.next_in = (Bytef *)source;
  stream.avail_in = (uInt)sourceLength;
  if (stream.avail_in != sourceLength) return Z_BUF_ERROR;
  uInt space = (uInt)*destLength;
  if (space != *destLength) return Z_BUF_ERROR;
  stream.zalloc = 0;
  stream.zfree = 0;
  int result = inflateInit(&stream);
  if (result != Z_OK) return result;
  int full = 0;
  do {
    stream.next_out = dest;
    stream.avail_out = space;
    result = inflate(&stream, Z_FINISH);
    if (result == Z_STREAM_END) break;
    if (result == Z_NEED_DICT || (result == Z_BUF_ERROR && stream.avail_in == 0)) result = Z_DATA_ERROR;
    if (result != Z_BUF_ERROR) {
      inflateEnd(&stream);
      return result;
    }
    ++full;
  } while (stream.avail_out == 0);
  *destLength = stream.total_out;
  result = inflateEnd(&stream);
  if (result != Z_OK) return result;
  return full ? Z_BUF_ERROR : Z_OK;
}
