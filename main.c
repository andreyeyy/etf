#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>

const char *USAGE = "Usage:\netf <size> <filename>\n\nExamples:\netf 1.9M foo.txt\netf 2.25G \"foo bar.txt\"\n";

size_t parse_filesize(const char *filesize) {
  char *end;
  double d = strtod(filesize, &end);
  char letter = tolower(*end);

  if (letter == 'b') return (size_t) (d);
  if (letter == 'k') return (size_t) (d * 1024);
  if (letter == 'm') return (size_t) (d * 1024 * 1024);
  if (letter == 'g') return (size_t) (d * 1024 * 1024 * 1024);
  if (letter == 't') return (size_t) (d * 1024 * 1024 * 1024 * 1024);
  fputs(USAGE, stdout);
  exit(1);
}

void write_entropy(size_t size, const char *filename) {
  FILE *urandom = fopen("/dev/urandom", "rb");
  FILE *dst = fopen(filename, "wb");
  if (dst == NULL) {
    perror(filename);
    exit(1);
  }
  
  uint8_t buf[4096];
  while (size > 0) {
    size_t chunk_size;

    if (size > sizeof(buf)) chunk_size = sizeof(buf);
    else chunk_size = size;

    size_t read_size = fread(buf, 1, chunk_size, urandom);
    if (read_size == 0) break;
    fwrite(buf, 1, read_size, dst);

    size -= read_size;
  }
  fclose(urandom);
  fclose(dst);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fputs(USAGE, stdout);
    return 1;
  }
  const char *filesize_string = argv[1];
  const char *filename = argv[2];

  size_t filesize = parse_filesize(filesize_string);
  write_entropy(filesize, filename);

  return 0;
}
