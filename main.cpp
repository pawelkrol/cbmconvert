#include "cbmconvert.h"
#include "parseargs.h"

#include <iostream>
#include <optional>

int main(int argc, const char **argv) {
  std::optional<program_arguments> args = parse_args(argc, argv);
  if (args.has_value()) {
    std::cerr << "Converting '" << args->input_name << "' to '" << args->output_name << "'...";
    convert_file(args.value());
    std::cerr << " success!" << std::endl;
    return 0;
  }
  else {
    return 1;
  }
}
