#include "cbmconvert.h"

#include "cbmgfx.h"
#include "fileutils.h"
#include "parseargs.h"

#include <boost/filesystem.hpp>
#include <iostream>
#include <map>
#include <memory>
#include <string>

namespace fs = boost::filesystem;

namespace {

using file_loader_fun_ptr = PixelMapPtr(*)(program_arguments);

using file_saver_fun_ptr = void(*)(program_arguments, PixelMap *);

using file_converter_fun_ptr = void(*)(program_arguments);

template<typename T>
using cbm_loader_fun_ptr = T *(*)(std::byte *, std::size_t);

using fli_loader_fun_ptr = cbm_loader_fun_ptr<FLI>;

using hpi_loader_fun_ptr = cbm_loader_fun_ptr<Hires>;

using ifli_loader_fun_ptr = cbm_loader_fun_ptr<IFLI>;

using mcp_loader_fun_ptr = cbm_loader_fun_ptr<Multicolour>;

template<typename T>
using cbm_get_pixels_fun_ptr = PixelMap *(*)(T *, colour_palette);

template<typename T>
struct cbm_deleter {
  void operator()(T *cbm);
};

template<>
struct cbm_deleter<FLI> {
  void operator()(FLI *fli) {
    delete_fli(fli);
  }
};

template<>
struct cbm_deleter<Hires> {
  void operator()(Hires *hpi) {
    delete_hpi(hpi);
  }
};

template<>
struct cbm_deleter<IFLI> {
  void operator()(IFLI *ifli) {
    delete_ifli(ifli);
  }
};

template<>
struct cbm_deleter<Multicolour> {
  void operator()(Multicolour *mcp) {
    delete_mcp(mcp);
  }
};

template<typename T>
using cbm_ptr = std::unique_ptr<T, cbm_deleter<T>>;

template<typename T>
cbm_ptr<T> load_cbm(
    fs::path input_file,
    cbm_loader_fun_ptr<T> load_cbm) {
  auto [data, size] = read_file(input_file);
  T *cbm = load_cbm(data.get(), size);
  return cbm_ptr<T>(std::move(cbm));
}

template<typename T>
PixelMapPtr get_pixels(
    T *cbm,
    colour_palette palette,
    cbm_get_pixels_fun_ptr<T> cbm_get_pixels) {
  PixelMap *pix = cbm_get_pixels(cbm, palette);
  return PixelMapPtr(std::move(pix));
}

std::map<file_format, std::streamsize> file_sizes{
 { file_format_aas, 0x2722 },
 { file_format_art, 0x232a },
 { file_format_fcp, 0x2714 },
 { file_format_fd2, 0x4401 },
 { file_format_fun, 0x839e },
 { file_format_gun, 0x8343 },
 { file_format_kla, 0x2713 },
};

struct aas_deleter {
  void operator()(std::byte *aas_data) {
    delete_aas(aas_data);
  }
};

struct art_deleter {
  void operator()(std::byte *art_data) {
    delete_art(art_data);
  }
};

struct fcp_deleter {
  void operator()(std::byte *fcp_data) {
    delete_fcp(fcp_data);
  }
};

struct kla_deleter {
  void operator()(std::byte *kla_data) {
    delete_kla(kla_data);
  }
};

using aas_data_ptr = std::unique_ptr<std::byte, aas_deleter>;

using art_data_ptr = std::unique_ptr<std::byte, art_deleter>;

using fcp_data_ptr = std::unique_ptr<std::byte, fcp_deleter>;

using kla_data_ptr = std::unique_ptr<std::byte, kla_deleter>;

using export_hpi_fun_ptr = std::byte *(*)(Hires *);

template<typename T, export_hpi_fun_ptr F>
T export_hpi(Hires *hpi) {
  std::byte *data = F(hpi);
  return T(std::move(data));
}

using export_mcp_fun_ptr = std::byte *(*)(Multicolour *);

template<typename T, export_mcp_fun_ptr F>
T export_mcp(Multicolour *mcp) {
  std::byte *data = F(mcp);
  return T(std::move(data));
}

void cbm_saver(program_arguments args, std::byte *data) {
  write_file(args.output_file, data, file_sizes.at(args.output_format));
}

cbm_ptr<Hires> art_loader(program_arguments args) {
  return load_cbm<Hires>(args.input_file, load_art);
}

cbm_ptr<Multicolour> aas_loader(program_arguments args) {
  return load_cbm<Multicolour>(args.input_file, load_aas);
}

cbm_ptr<Multicolour> fcp_loader(program_arguments args) {
  return load_cbm<Multicolour>(args.input_file, load_fcp);
}

cbm_ptr<FLI> fd2_loader(program_arguments args) {
  return load_cbm<FLI>(args.input_file, load_fd2);
}

cbm_ptr<IFLI> fun_loader(program_arguments args) {
  return load_cbm<IFLI>(args.input_file, load_fun);
}

cbm_ptr<IFLI> gun_loader(program_arguments args) {
  return load_cbm<IFLI>(args.input_file, load_gun);
}

cbm_ptr<Multicolour> kla_loader(program_arguments args) {
  return load_cbm<Multicolour>(args.input_file, load_kla);
}

template<typename T, export_mcp_fun_ptr F>
void mcp_saver(program_arguments args, Multicolour *mcp) {
  T data = export_mcp<T, F>(mcp);
  cbm_saver(args, data.get());
}

template<typename T, export_hpi_fun_ptr F>
void hpi_saver(program_arguments args, Hires *hpi) {
  T data = export_hpi<T, F>(hpi);
  cbm_saver(args, data.get());
}

void aas_saver(program_arguments args, Multicolour *mcp) {
  mcp_saver<aas_data_ptr, export_aas>(args, mcp);
}

void art_saver(program_arguments args, Hires *hpi) {
  hpi_saver<art_data_ptr, export_art>(args, hpi);
}

void fcp_saver(program_arguments args, Multicolour *mcp) {
  mcp_saver<fcp_data_ptr, export_fcp>(args, mcp);
}

void kla_saver(program_arguments args, Multicolour *mcp) {
  mcp_saver<kla_data_ptr, export_kla>(args, mcp);
}

template<typename T>
using cbm2png_fun_ptr = void(*)(T *, const char *, enum colour_palette);

using hpi2png_fun_ptr = cbm2png_fun_ptr<Hires>;

using mcp2png_fun_ptr = cbm2png_fun_ptr<Multicolour>;

template<typename T, cbm2png_fun_ptr<T> F>
void png_saver(program_arguments args, T *mcp) {
  F(mcp, file_path(args.output_file).c_str(), args.palette);
}

void png_fli_saver(program_arguments args, FLI *fli) {
  png_saver<FLI, fli2png>(args, fli);
}

void png_ifli_saver(program_arguments args, IFLI *ifli) {
  png_saver<IFLI, ifli2png>(args, ifli);
}

void png_hpi_saver(program_arguments args, Hires *hpi) {
  png_saver<Hires, hpi2png>(args, hpi);
}

void png_mcp_saver(program_arguments args, Multicolour *mcp) {
  png_saver<Multicolour, mcp2png>(args, mcp);
}

void aas2fcp(program_arguments args) {
  cbm_ptr<Multicolour> mcp = aas_loader(args);
  fcp_saver(args, mcp.get());
}

void aas2kla(program_arguments args) {
  cbm_ptr<Multicolour> mcp = aas_loader(args);
  kla_saver(args, mcp.get());
}

void aas2png(program_arguments args) {
  cbm_ptr<Multicolour> mcp = aas_loader(args);
  png_mcp_saver(args, mcp.get());
}

void art2png(program_arguments args) {
  cbm_ptr<Hires> hpi = art_loader(args);
  png_hpi_saver(args, hpi.get());
}

void fcp2aas(program_arguments args) {
  cbm_ptr<Multicolour> mcp = fcp_loader(args);
  aas_saver(args, mcp.get());
}

void fcp2kla(program_arguments args) {
  cbm_ptr<Multicolour> mcp = fcp_loader(args);
  kla_saver(args, mcp.get());
}

void fcp2png(program_arguments args) {
  cbm_ptr<Multicolour> mcp = fcp_loader(args);
  png_mcp_saver(args, mcp.get());
}

void fli2png(program_arguments args) {
  cbm_ptr<FLI> fli = fd2_loader(args);
  png_fli_saver(args, fli.get());
}

void fun2png(program_arguments args) {
  cbm_ptr<IFLI> ifli = fun_loader(args);
  png_ifli_saver(args, ifli.get());
}

void gun2png(program_arguments args) {
  cbm_ptr<IFLI> ifli = gun_loader(args);
  png_ifli_saver(args, ifli.get());
}

void kla2aas(program_arguments args) {
  cbm_ptr<Multicolour> mcp = kla_loader(args);
  aas_saver(args, mcp.get());
}

void kla2fcp(program_arguments args) {
  cbm_ptr<Multicolour> mcp = kla_loader(args);
  fcp_saver(args, mcp.get());
}

void kla2png(program_arguments args) {
  cbm_ptr<Multicolour> mcp = kla_loader(args);
  png_mcp_saver(args, mcp.get());
}

cbm_ptr<Hires> png_hpi_loader(program_arguments args) {
  return cbm_ptr<Hires>(png2hpi(file_path(args.input_file).c_str(), args.interpolate, args.palette));
}

cbm_ptr<Multicolour> png_mcp_loader(program_arguments args) {
  return cbm_ptr<Multicolour>(png2mcp(file_path(args.input_file).c_str(), args.background, args.interpolate, args.palette));
}

void png2aas(program_arguments args) {
  cbm_ptr<Multicolour> mcp = png_mcp_loader(args);
  aas_saver(args, mcp.get());
}

void png2art(program_arguments args) {
  cbm_ptr<Hires> hpi = png_hpi_loader(args);
  art_saver(args, hpi.get());
}

void png2fcp(program_arguments args) {
  cbm_ptr<Multicolour> mcp = png_mcp_loader(args);
  fcp_saver(args, mcp.get());
}

void png2kla(program_arguments args) {
  cbm_ptr<Multicolour> mcp = png_mcp_loader(args);
  kla_saver(args, mcp.get());
}

std::map<file_format, std::map<file_format, file_converter_fun_ptr>> file_converters{
  { file_format_aas, {
    { file_format_fcp, aas2fcp },
    { file_format_kla, aas2kla },
    { file_format_png, aas2png },
  } },
  { file_format_art, {
    { file_format_png, art2png },
  } },
  { file_format_fcp, {
    { file_format_aas, fcp2aas },
    { file_format_kla, fcp2kla },
    { file_format_png, fcp2png },
  } },
  { file_format_fd2, {
    { file_format_png, fli2png },
  } },
  { file_format_fun, {
    { file_format_png, fun2png },
  } },
  { file_format_gun, {
    { file_format_png, gun2png },
  } },
  { file_format_kla, {
    { file_format_aas, kla2aas },
    { file_format_fcp, kla2fcp },
    { file_format_png, kla2png },
  } },
  { file_format_png, {
    { file_format_aas, png2aas },
    { file_format_art, png2art },
    { file_format_fcp, png2fcp },
    { file_format_kla, png2kla },
  } },
};

}  // anonymous namespace

void convert_file(program_arguments args) {
  file_converter_fun_ptr file_converter = file_converters.at(args.input_format).at(args.output_format);

  fs::path output_file = args.output_file;
  if (args.force && file_exists(output_file)) {
    unlink_file(output_file);
  }

  file_converter(args);
}

void fail(const std::string& msg) {
  std::cout << " failed!" << std::endl;
  std::cerr << "Error: " << msg << std::endl;
  exit(1);
}
