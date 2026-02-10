#pragma once

#include "unit.hpp"
#include <cstdint>
#include <fstream>
#include <ios>
#include <string>
struct DnaLoader {
  static std::ifstream::pos_type filesize(const char *filename) {
    std::ifstream in(filename, std::ifstream::ate | std::ifstream::binary);
    return in.tellg();
  }

  static uint64_t getDnaCount(const std::string &filename, uint64_t bytes_count) {
    return filesize(filename.c_str()) / bytes_count;
  }

  static DNA loadDnaFromFile(const std::string &filename, uint64_t bytes_count, uint64_t offset,
                             bool from_end = false) {
    std::ifstream infile(filename, std::ios_base::binary);
    DNA dna(bytes_count * 8);
    if (!infile)
      return dna;

    if (!from_end)
      infile.seekg(offset * bytes_count, std::ios_base::beg);
    else
      infile.seekg(offset * bytes_count, std::ios_base::end);

    infile.read(reinterpret_cast<char *>(dna.code.data()), bytes_count);
    return dna;
  }

  static void writeDnaToFile(const std::string &filename, const DNA &dna) {
    std::ofstream outfile(filename, std::ios::binary | std::ios::app);
    outfile.write(reinterpret_cast<const char *>(dna.code.data()), dna.code.size());
  }
};
