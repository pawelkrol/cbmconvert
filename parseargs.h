#pragma once

#include "cbmgfx.h"

#include <boost/filesystem.hpp>
#include <cstdint>
#include <optional>

enum file_format {
  file_format_aas = 0,
  file_format_art = 1,
  file_format_fcp = 2,
  file_format_fd2 = 3,
  file_format_fun = 4,
  file_format_gun = 5,
  file_format_kla = 6,
  file_format_png = 7,
};

struct source_config {
  bool can_have_background;
  bool can_interpolate;
};

struct program_arguments {
  uint8_t background;
  bool force;
  bool interpolate;
  colour_palette palette;
  boost::filesystem::path input_file;
  boost::filesystem::path output_file;
  std::string input_name;
  std::string output_name;
  file_format input_format;
  file_format output_format;
};

std::optional<program_arguments> parse_args(int argc, const char **argv);
