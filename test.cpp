#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "cbmconvert.h"
#include "fileutils.h"
#include "parseargs.h"

#include "doctest/doctest.h"

#include <algorithm>
#include <boost/filesystem.hpp>
#include <boost/regex.hpp>
#include <iostream>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

namespace fs = boost::filesystem;

namespace {

const fs::path fixtures = fs::path("fixtures");

const fs::path desolate_art = fixtures / "desolate.art";
const fs::path frighthof83_aas = fixtures / "frighthof83.aas";
const fs::path frighthof83_fcp = fixtures / "frighthof83.fcp";
const fs::path frighthof83_kla = fixtures / "frighthof83.kla";
const fs::path stella_fd2 = fixtures / "stella.fd2";
const fs::path zlypan_fun = fixtures / "zlypan.fun";
const fs::path scissors_gun = fixtures / "scissors.gun";

const fs::path desolate_png = fixtures / "desolate.png";
const fs::path frighthof83_png = fixtures / "frighthof83.png";

std::vector<std::string> split_string(const std::string& s, const char delimiter) {
  std::istringstream iss{s};
  std::string item;
  std::vector<std::string> result;
  while (std::getline(iss, item, delimiter)) {
    result.push_back(item);
  }
  return result;
}

bool match_validation_errors(const std::string& command, const std::string& error) {
  const std::vector<std::string> args = split_string(command, ' ');
  int argc = args.size();
  const char **argv = static_cast<const char **>(malloc(sizeof(char *) * argc));
  const char **arg = argv;
  std::for_each(args.cbegin(), args.cend(), [&arg](const std::string& command) {
    *(arg++) = command.data();
  });

  std::ostringstream oss;
  std::streambuf *cerr_streambuf = std::cerr.rdbuf();
  std::cerr.rdbuf(oss.rdbuf());

  std::optional<program_arguments> parsed_args = parse_args(argc, argv);
  CHECK_EQ(parsed_args, std::nullopt);

  std::cerr.rdbuf(cerr_streambuf);
  free(argv);

  std::ostringstream expected;
  expected << "^" << error << ".*";

  const boost::regex e(expected.str());
  bool result = regex_match(oss.str(), e);

  if (!result) {
    std::cerr << command << "\n";
    std::cerr << oss.str();
  }

  return result;
}

void test_file_conversion(const std::vector<std::string>& command) {
  int argc = command.size();
  const char **argv = static_cast<const char **>(malloc(sizeof(char *) * argc));
  const char **arg = argv;
  std::for_each(command.cbegin(), command.cend(), [&arg](const std::string& term) {
    *(arg++) = term.data();
  });

  std::optional<program_arguments> args = parse_args(argc, argv);
  convert_file(args.value());
}

}  // anonymous namesapce

TEST_CASE("parse_args") {
  using parse_args_test_case = std::tuple<std::vector<std::string>, std::string>;

  std::ostringstream output_file_already_exists_error;
  output_file_already_exists_error << "Error: file '" << file_path(frighthof83_png) << "' already exists";

  std::vector<parse_args_test_case> parse_args_test_cases{
    {
      { "cbmconvert" },
      "Error: the option '--input-file' is required but missing",
    },
    {
      { "cbmconvert", file_path(frighthof83_fcp) },
      "Error: the option '--output-file' is required but missing",
    },
    {
      { "cbmconvert", "input.fcp", "output.png" },
      "Error: file 'input.fcp' does not exist",
    },
    {
      { "cbmconvert", file_path(frighthof83_fcp), file_path(frighthof83_png) },
      output_file_already_exists_error.str(),
    },
    {
      { "cbmconvert", file_path(fs::path("./LICENSE.md")), "output.png" },
      "Error: file format '.md' is not supported",
    },
    {
      { "cbmconvert", file_path(frighthof83_fcp), "output.ufl" },
      "Error: file format '.ufl' is not supported",
    },
    {
      { "cbmconvert", file_path(frighthof83_aas), "output.art" },
      "Error: conversion from '.aas' to '.art' is not supported",
    },
    {
      { "cbmconvert", "--palette=ccs64", file_path(frighthof83_fcp), "output.png" },
      "Error: 'ccs64' is not a valid colour palette",
    },
    {
      { "cbmconvert", "--background=6", file_path(frighthof83_fcp), "output.png" },
      "Error: 'background' is not a valid parameter for this conversion type",
    },
    {
      { "cbmconvert", "--background=100", file_path(frighthof83_png), "output.fcp" },
      "Error: '100' is not a valid background colour",
    },
    {
      { "cbmconvert", "--interpolate", file_path(frighthof83_fcp), "output.png" },
      "Error: 'interpolate' is not a valid parameter for this conversion type",
    },
  };

  for (auto [args, error] : parse_args_test_cases) {
    std::ostringstream cmd;
    std::for_each(args.cbegin(), args.cend(), [&cmd](const std::string& s) {
      cmd << s << " ";
    });

    CHECK(match_validation_errors(cmd.str(), error));
  }
}

TEST_CASE("aas2fcp") {
  const std::string temp_fcp = "temp.fcp";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_aas), temp_fcp };
  test_file_conversion(args);

  fs::remove(temp_fcp);
}

TEST_CASE("aas2kla") {
  const std::string temp_kla = "temp.kla";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_aas), temp_kla };
  test_file_conversion(args);

  fs::remove(temp_kla);
}

TEST_CASE("aas2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_aas), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("art2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(desolate_art), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("fcp2aas") {
  const std::string temp_aas = "temp.aas";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_fcp), temp_aas };
  test_file_conversion(args);

  fs::remove(temp_aas);
}

TEST_CASE("fcp2kla") {
  const std::string temp_kla = "temp.kla";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_fcp), temp_kla };
  test_file_conversion(args);

  fs::remove(temp_kla);
}

TEST_CASE("fcp2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_fcp), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("fli2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(stella_fd2), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("fun2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(zlypan_fun), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("gfun2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(scissors_gun), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("kla2aas") {
  const std::string temp_aas = "temp.aas";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_kla), temp_aas };
  test_file_conversion(args);

  fs::remove(temp_aas);
}

TEST_CASE("kla2fcp") {
  const std::string temp_fcp = "temp.fcp";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_kla), temp_fcp };
  test_file_conversion(args);

  fs::remove(temp_fcp);
}

TEST_CASE("kla2png") {
  const std::string temp_png = "temp.png";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_kla), temp_png };
  test_file_conversion(args);

  fs::remove(temp_png);
}

TEST_CASE("png2aas") {
  const std::string temp_aas = "temp.aas";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_png), temp_aas };
  test_file_conversion(args);

  fs::remove(temp_aas);
}

TEST_CASE("png2art") {
  const std::string temp_art = "temp.art";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(desolate_png), temp_art };
  test_file_conversion(args);

  fs::remove(temp_art);
}

TEST_CASE("png2fcp") {
  const std::string temp_fcp = "temp.fcp";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_png), temp_fcp };
  test_file_conversion(args);

  fs::remove(temp_fcp);
}

TEST_CASE("png2kla") {
  const std::string temp_kla = "temp.kla";

  std::vector<std::string> args{ "cbmconvert", "--force", file_path(frighthof83_png), temp_kla };
  test_file_conversion(args);

  fs::remove(temp_kla);
}
