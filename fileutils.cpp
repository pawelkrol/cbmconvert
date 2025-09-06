#include "fileutils.h"

#include "cbmconvert.h"

#include <boost/filesystem.hpp>
#include <cstddef>
#include <fstream>
#include <ios>
#include <memory>
#include <string>
#include <utility>

namespace fs = boost::filesystem;

bool file_exists(fs::path file) {
  bool result = false;
  std::fstream fs(file, std::fstream::in);
  if (fs.good()) {
    result = true;
  }
  fs.close();
  return result;
}

std::string file_extension(fs::path file) {
  return file.extension().string();
}

std::string file_name(boost::filesystem::path file) {
  return file.filename().string();
}

std::string file_path(boost::filesystem::path file) {
  return fs::absolute(file).string();
}

std::tuple<std::unique_ptr<std::byte>, std::size_t> read_file(fs::path file) {
  std::string full_path = file_path(file);
  std::ifstream ifs(full_path, std::ios::in | std::ios::binary);
  if (!ifs.is_open()) {
    fail(std::string("Unable to open file: ") + full_path);
  }
  const std::size_t& size = fs::file_size(full_path);
  std::byte *data = new std::byte[size];
  ifs.read(reinterpret_cast<char *>(data), size);
  ifs.close();
  return std::make_tuple(std::unique_ptr<std::byte>(std::move(data)), size);
}

void unlink_file(boost::filesystem::path file) {
  std::string full_path = file_path(file);
  fs::remove(full_path);
}

void write_file(fs::path file, std::byte *data, std::streamsize size) {
  std::string full_path = fs::absolute(file).string();
  std::ofstream ofs(full_path, std::ios::out | std::ios::binary);
  if (!ofs.is_open()) {
    fail(std::string("Unable to open file: ") + full_path);
  }
  ofs.write(reinterpret_cast<char *>(data), size);
  ofs.close();
}
