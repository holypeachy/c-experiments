#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <inttypes.h>

struct header {
  uint8_t i_class;
  uint8_t i_data;
  uint8_t i_version;
  uint8_t i_osabi;
  uint8_t i_abiversion;
  uint8_t i_pad[7];

  uint8_t type[2];
  uint8_t machine[2];
  uint8_t version[4];
  uint8_t entry[8];
  uint8_t phoff[8];
  uint8_t shoff[8];
  uint8_t flags[4];
  uint8_t ehsize[2];
  uint8_t phentsize[2];
  uint8_t phnum[2];
  uint8_t shentsize[2];
  uint8_t shnum[2];
  uint8_t shstrndx[2];
};

struct header header;

void rheader(FILE *file);
void rfield(uint8_t *buff, size_t n, FILE *f);
void interpret(void);
void type(uint8_t top, uint8_t bottom);
void toBigE(uint8_t *buff, uint8_t *from, size_t n);
void printAddress(bool is64, uint8_t *bytes);
void printHex(uint8_t *bytes, size_t n);
uint64_t byteToU64(uint8_t *bytes, size_t n);

int main(int argc, char **argv){
  if (argc < 2){
    puts("Provide a file");
    return 0;
  }

  FILE *file = fopen(argv[1], "rb");
  if (file == NULL){
    puts("Error opening file");
    return 1;
  }

  rheader(file);
  interpret();

  fclose(file);
  return 0;
}

void interpret(void){
  puts("-- ELF Header");
  bool is64 = false;
  if (header.i_class == 2){
    is64 = true;
    puts("Class: ELF64");
  } else{
    puts("Class: ELF32");
  }


  printf("Data: ");
  if (header.i_data == 1){
    puts("little endian");
  } else if (header.i_data == 2){
    puts("big endian");
  } else{
    puts("Invalid");
  }

  printf("Version: %d\n", header.i_version);

  printf("OS/ABI: ");
  switch (header.i_osabi) {
    case 0x00:
      puts("System V");
      break;
    case 0x02:
      puts("NetBSD");
      break;
    case 0x03:
      puts("Linux");
      break;
    case 0x06:
      puts("Solaris");
      break;
    case 0x09:
      puts("FreeBSD");
      break;
    case 0x0c:
      puts("OpenBSD");
      break;
    default:
      puts("Uknown");
      break;
  }

  printf("ABI Version: 0x%x\n", header.i_abiversion);

  printf("Type: ");
  if (header.i_data == 1){
    type(header.type[1], header.type[0]);
  } else if (header.i_data == 2){
    type(header.type[0], header.type[1]);
  } else{
    puts("invalid endianness");
  }

  printf("Machine: ");
  uint8_t mach;
  if (header.i_data == 1) mach = header.machine[0];
  else if (header.i_data == 2) mach = header.machine[1];
  else{
    puts("Uknown");
    goto after;
  }

  switch (mach) {
    case 0:
      printf("Uknown");
      break;
    case 0x03:
      printf("x86");
      break;
    case 0x28:
      printf("ARM");
      break;
    case 0x3e:
      printf("AMD x86-64");
      break;
    case 0xb7:
      printf("Armv8/AArch64");
      break;
    default:
      printf("Unknown");
      break;
  }
  printf(" (0x%x)\n", mach);

  after:

  printf("Version: ");
  if (header.i_data == 1) mach = header.version[0];
  else if (header.i_data == 2) mach = header.version[3];
  else{
    puts("Invalid Endianness");
    goto after2;
  }
  printf("0x%x\n", mach);

  after2:

  printf("Entry Point Address: 0x");
  printAddress(is64, header.entry);

  printf("Program Header Table Offset: %" PRIu64 " (bytes into file)\n", byteToU64(header.phoff, is64 ? 8 : 4));

  printf("Section Header Table Offset: %" PRIu64 " (bytes into file)\n", byteToU64(header.shoff, is64 ? 8 : 4));

  printf("Flags: 0x");
  printHex(header.flags, 4);
}

uint64_t byteToU64(uint8_t *bytes, size_t n){
  uint64_t res = 0;

  uint8_t buff[8];
  if (header.i_data == 1){
    toBigE(buff, bytes, n);
  } else if (header.i_data == 2){
    memcpy(buff, bytes, n);
  } else{
    return 0;
  }

  for (size_t i = 0; i < n; i++){
    res = res << 8;
    res = res | buff[i];
  }

  return res;
}

void printAddress(bool is64, uint8_t *bytes){
  printHex(bytes, is64 ? 8 : 4);
}

void printHex(uint8_t *bytes, size_t n){
  uint8_t buff[8];
  if (header.i_data == 1){
    toBigE(buff, bytes, n);
  } else if (header.i_data == 2){
    memcpy(buff, bytes, n);
  } else{
    puts("Invalid Endianness");
    return;
  }

  bool lead = true;
  for (size_t i = 0; i < n; i++){
    if (lead && buff[i] == 0 && i < n - 1){
      continue;
    }
    printf(lead ? "%x" : "%02x", (unsigned int)buff[i]);
    lead = false;
  }
  puts("");
}

void toBigE(uint8_t *buff, uint8_t *from, size_t n){
  for (size_t i = 0; i < n; i++){
    buff[n - 1 - i] = from[i];
  }
}

void type(uint8_t top, uint8_t bottom){
  if (top == 0){
    switch (bottom) {
     case 0:
       puts("NONE");
       break;
     case 0x01:
       puts("REL");
       break;
     case 0x02:
       puts("EXEC");
       break;
     case 0x03:
       puts("DYN");
       break;
     case 0x04:
       puts("CORE");
       break;
     default:
       puts("Unknown");
       break;
    }
  } else puts("Uknown");
}

void rheader(FILE *file){
  uint8_t buff[8];

  uint8_t elf0[] = {0x7f, 0x45, 0x4c, 0x46};
  rfield(buff, 4, file);
  for (size_t i = 0; i < 4; i++){
    if (buff[i] != elf0[i]){
      puts("File is not ELF");
      exit(1);
    }
  }

  rfield(buff, 1, file);
  header.i_class = buff[0];
  bool is64;
  if (header.i_class == 1){
    is64 = false;
  } else if (header.i_class == 2) {
    is64 = true;
  } else {
    puts("Invalid	e_ident[EI_CLASS]");
    exit(1);
  }

  rfield(buff, 1, file);
  header.i_data = buff[0];

  rfield(buff, 1, file);
  header.i_version = buff[0];

  rfield(buff, 1, file);
  header.i_osabi= buff[0];

  rfield(buff, 1, file);
  header.i_abiversion= buff[0];

  rfield(buff, 7, file);
  memcpy(header.i_pad, buff, 7);

  rfield(buff, 2, file);
  memcpy(header.type, buff, 2);

  rfield(buff, 2, file);
  memcpy(header.machine, buff, 2);

  rfield(buff, 4, file);
  memcpy(header.version, buff, 4);

  if (is64){
    rfield(buff, 8, file);
    memcpy(header.entry, buff, 8);
    rfield(buff, 8, file);
    memcpy(header.phoff, buff, 8);
    rfield(buff, 8, file);
    memcpy(header.shoff, buff, 8);
  } else{
    rfield(buff, 4, file);
    memcpy(header.entry, buff, 4);
    rfield(buff, 4, file);
    memcpy(header.phoff, buff, 4);
    rfield(buff, 4, file);
    memcpy(header.shoff, buff, 4);
  }

  rfield(buff, 4, file);
  memcpy(header.flags, buff, 4);

  rfield(buff, 2, file);
  memcpy(header.ehsize, buff, 2);

  rfield(buff, 2, file);
  memcpy(header.phentsize, buff, 2);

  rfield(buff, 2, file);
  memcpy(header.phnum, buff, 2);

  rfield(buff, 2, file);
  memcpy(header.shentsize, buff, 2);

  rfield(buff, 2, file);
  memcpy(header.shnum, buff, 2);

  rfield(buff, 2, file);
  memcpy(header.shstrndx, buff, 2);
}

void rfield(uint8_t *buff, size_t n, FILE *f){
  size_t bytes_read = fread(buff, sizeof(uint8_t), n, f);
  if (bytes_read != n){
    puts("Err: Bytes read do not match");
    exit(1);
  }
}
