#pragma once

#include "cbmgfx.h"
#include "parseargs.h"

#include <boost/filesystem.hpp>
#include <memory>
#include <string>

void convert_file(program_arguments);

void fail(const std::string&);
