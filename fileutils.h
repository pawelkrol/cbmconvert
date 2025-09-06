#pragma once

#include <boost/filesystem.hpp>
#include <cstddef>
#include <ios>
#include <memory>
#include <string>
#include <tuple>

bool file_exists(boost::filesystem::path);

std::string file_extension(boost::filesystem::path);

std::string file_name(boost::filesystem::path);

std::string file_path(boost::filesystem::path);

std::tuple<std::unique_ptr<std::byte>, std::size_t> read_file(boost::filesystem::path);

void unlink_file(boost::filesystem::path);

void write_file(boost::filesystem::path, std::byte *, std::streamsize);
