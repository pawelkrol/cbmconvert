#include "parseargs.h"

#include "fileutils.h"

#include <boost/program_options.hpp>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <set>

namespace fs = boost::filesystem;
namespace po = boost::program_options;

namespace {

constexpr int default_background = 0;

const std::string default_palette = "default";

const std::map<std::string, colour_palette> colour_palettes{
  { "default",        colour_palette_default        },
  { "pepto",          colour_palette_pepto          },
  { "colodore",       colour_palette_colodore       },
  { "vice",           colour_palette_vice           },
  { "palette_6569r5", colour_palette_palette_6569r5 },
};

const std::map<file_format, std::set<file_format>> valid_conversions{
  { file_format_aas, { file_format_fcp, file_format_kla, file_format_png } },
  { file_format_art, { file_format_png } },
  { file_format_fcp, { file_format_aas, file_format_kla, file_format_png } },
  { file_format_fd2, { file_format_png } },
  { file_format_fun, { file_format_png } },
  { file_format_gun, { file_format_png } },
  { file_format_kla, { file_format_aas, file_format_fcp, file_format_png } },
  { file_format_png, { file_format_aas, file_format_art, file_format_fcp, file_format_kla } },
};

const std::map<file_format, source_config> source_configs{
  { file_format_aas, { false, false } },
  { file_format_art, { false, false } },
  { file_format_fcp, { false, false } },
  { file_format_fd2, { false, false } },
  { file_format_fun, { false, false } },
  { file_format_gun, { false, false } },
  { file_format_kla, { false, false } },
  { file_format_png, { true, true  } },
};

const std::map<std::string, file_format> file_formats{
  { ".aas", file_format_aas },
  { ".art", file_format_art },
  { ".fcp", file_format_fcp },
  { ".fd2", file_format_fd2 },
  { ".fun", file_format_fun },
  { ".gun", file_format_gun },
  { ".kla", file_format_kla },
  { ".png", file_format_png },
};

}  // anonymous namespace

std::optional<program_arguments> parse_args(int argc, const char **argv) {
  po::options_description desc
    ("\ncbmconvert 1.2.0 - versatile CBM graphics file converter"
     "\nCopyright (C) 2025-09-27 by Pawel Krol\n"
     "\nUsage: cbmconvert [--background=<0..15>] [--force] [--interpolate] \\"
     "\n                  [--palette=<colodore|palette_6569r5|pepto|vice>] \\"
     "\n                  <input-file> <output-file>"
     "\nArguments");

  int background;
  std::string palette;

  desc.add_options()
    ("help,h", "produce help message")
    ("background", po::value<int>(&background)->default_value(default_background), "(optional) background colour of a multicolour image")
    ("force,f", "(optional) force overwrite of an existing output file")
    ("interpolate", "(optional) interpolate extraneous pixels to the nearest valid colour")
    ("palette", po::value<std::string>(&palette)->default_value(default_palette), "(optional) select custom colour palette")
    ("input-file", po::value<std::string>()->required(), "input file (CBM/PNG picture)")
    ("output-file", po::value<std::string>()->required(), "output file (CBM/PNG picture)");

  po::positional_options_description pos_desc;
  pos_desc.add("input-file", 1);
  pos_desc.add("output-file", 1);

  po::variables_map vm;

  try {
    po::store(po::command_line_parser(argc, argv).
              options(desc).
              positional(pos_desc).
              run(), vm);
    po::notify(vm);
  } catch (po::error& err) {
    std::cerr << "Error: " << err.what() << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  if (vm.count("help")) {
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  std::string input_file = vm["input-file"].as<std::string>();
  std::string output_file = vm["output-file"].as<std::string>();

  fs::path in(input_file);
  fs::path out(output_file);

  if (!fs::exists(in) || !fs::is_regular_file(in)) {
    std::cerr << "Error: file '" << input_file << "' does not exist" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  bool force = vm.count("force") > 0;
  if (!force && fs::exists(out)) {
    std::cerr << "Error: file '" << output_file << "' already exists" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  std::string in_ext = file_extension(in);
  std::string out_ext = file_extension(out);

  if (in_ext.empty() || !file_formats.contains(in_ext)) {
    std::cerr << "Error: file format '" << in_ext << "' is not supported" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  if (out_ext.empty() || !file_formats.contains(out_ext)) {
    std::cerr << "Error: file format '" << out_ext << "' is not supported" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  file_format in_format = file_formats.at(file_extension(in));
  file_format out_format = file_formats.at(file_extension(out));

  if (!valid_conversions.at(in_format).contains(out_format)) {
    std::cerr << "Error: conversion from '" << in_ext << "' to '" << out_ext << "' is not supported" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  if (!colour_palettes.contains(palette)) {
    std::cerr << "Error: '" << palette << "' is not a valid colour palette" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  source_config config = source_configs.at(in_format);

  if (!config.can_have_background && background != default_background) {
    std::cerr << "Error: 'background' is not a valid parameter for this conversion type" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  if (background < 0 || background > 15) {
    std::cerr << "Error: '" << background << "' is not a valid background colour" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  bool interpolate = vm.count("interpolate") > 0;

  if (!config.can_interpolate && interpolate) {
    std::cerr << "Error: 'interpolate' is not a valid parameter for this conversion type" << std::endl;
    std::cerr << desc << std::endl;
    return std::nullopt;
  }

  return program_arguments{
    static_cast<uint8_t>(background),
    force,
    interpolate,
    colour_palettes.at(palette),
    in,
    out,
    file_name(in),
    file_name(out),
    in_format,
    out_format,
  };
}
