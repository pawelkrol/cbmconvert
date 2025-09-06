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

struct PixelMapDeleter {
  void operator()(PixelMap* pix);
};

using PixelMapPtr = std::unique_ptr<PixelMap, PixelMapDeleter>;

using file_loader_fun_ptr = PixelMapPtr(*)(program_arguments);

using file_saver_fun_ptr = void(*)(program_arguments, PixelMap *);

template<typename T>
using cbm_loader_fun_ptr = T *(*)(std::byte *, std::size_t);

using hpi_loader_fun_ptr = cbm_loader_fun_ptr<Hires>;

using mcp_loader_fun_ptr = cbm_loader_fun_ptr<Multicolour>;

template<typename T>
using cbm_get_pixels_fun_ptr = PixelMap *(*)(T *, colour_palette);

template<typename T>
struct cbm_deleter {
  void operator()(T* cbm);
};

template<>
struct cbm_deleter<Hires> {
  void operator()(Hires* hpi) {
    delete_hpi(hpi);
  }
};

template<>
struct cbm_deleter<Multicolour> {
  void operator()(Multicolour* mcp) {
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

PixelMapPtr hpi_loader(program_arguments args, hpi_loader_fun_ptr load_hpi) {
  cbm_ptr<Hires> hpi = load_cbm<Hires>(args.input_file, load_hpi);
  return get_pixels<Hires>(hpi.get(), args.palette, hpi_get_pixels);
}

PixelMapPtr mcp_loader(program_arguments args, mcp_loader_fun_ptr load_mcp) {
  cbm_ptr<Multicolour> mcp = load_cbm<Multicolour>(args.input_file, load_mcp);
  return get_pixels<Multicolour>(mcp.get(), args.palette, mcp_get_pixels);
}

PixelMapPtr aas_loader(program_arguments args) {
  return mcp_loader(args, load_aas);
}

PixelMapPtr art_loader(program_arguments args) {
  return hpi_loader(args, load_art);
}

PixelMapPtr fcp_loader(program_arguments args) {
  return mcp_loader(args, load_fcp);
}

PixelMapPtr kla_loader(program_arguments args) {
  return mcp_loader(args, load_kla);
}

PixelMapPtr png_hpi_loader(program_arguments args) {
  cbm_ptr<Hires> hpi = cbm_ptr<Hires>(png2hpi(file_path(args.input_file).c_str(), args.interpolate, args.palette));
  return get_pixels<Hires>(hpi.get(), args.palette, hpi_get_pixels);
}

PixelMapPtr png_mcp_loader(program_arguments args) {
  cbm_ptr<Multicolour> mcp = cbm_ptr<Multicolour>(png2mcp(file_path(args.input_file).c_str(), args.background, args.interpolate, args.palette));
  return get_pixels<Multicolour>(mcp.get(), args.palette, mcp_get_pixels);
}

using png_loader_fun_ptr = PixelMapPtr(*)(program_arguments);

std::map<file_format, png_loader_fun_ptr> png_loaders{
 { file_format_aas, png_mcp_loader },
 { file_format_art, png_hpi_loader },
 { file_format_fcp, png_mcp_loader },
 { file_format_kla, png_mcp_loader },
};

PixelMapPtr png_loader(program_arguments args) {
  return png_loaders.at(args.output_format)(args);
}

std::map<file_format, std::streamsize> file_sizes{
 { file_format_aas, 0x2722 },
 { file_format_art, 0x232a },
 { file_format_fcp, 0x2714 },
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

template<typename T, export_hpi_fun_ptr F>
void hpi_saver(program_arguments args, PixelMap *pix) {
  cbm_ptr<Hires> hpi = cbm_ptr<Hires>(pix2hpi(pix, args.interpolate));
  T data = export_hpi<T, F>(hpi.get());
  cbm_saver(args, data.get());
}

template<typename T, export_mcp_fun_ptr F>
void mcp_saver(program_arguments args, PixelMap *pix) {
  cbm_ptr<Multicolour> mcp = cbm_ptr<Multicolour>(pix2mcp(pix, args.background, args.interpolate));
  T data = export_mcp<T, F>(mcp.get());
  cbm_saver(args, data.get());
}

void aas_saver(program_arguments args, PixelMap *pix) {
  mcp_saver<aas_data_ptr, export_aas>(args, pix);
}

void art_saver(program_arguments args, PixelMap *pix) {
  hpi_saver<art_data_ptr, export_art>(args, pix);
}

void fcp_saver(program_arguments args, PixelMap *pix) {
  mcp_saver<fcp_data_ptr, export_fcp>(args, pix);
}

void kla_saver(program_arguments args, PixelMap *pix) {
  mcp_saver<kla_data_ptr, export_kla>(args, pix);
}

void png_hpi_saver(program_arguments args, PixelMap *pix) {
  cbm_ptr<Hires> hpi = cbm_ptr<Hires>(pix2hpi(pix, args.interpolate));
  hpi2png(hpi.get(), file_path(args.output_file).c_str(), args.palette);
}

void png_mcp_saver(program_arguments args, PixelMap *pix) {
  cbm_ptr<Multicolour> mcp = cbm_ptr<Multicolour>(pix2mcp(pix, args.background, args.interpolate));
  mcp2png(mcp.get(), file_path(args.output_file).c_str(), args.palette);
}

using png_saver_fun_ptr = void(*)(program_arguments, PixelMap *);

std::map<file_format, file_saver_fun_ptr> png_savers{
 { file_format_aas, png_mcp_saver },
 { file_format_art, png_hpi_saver },
 { file_format_fcp, png_mcp_saver },
 { file_format_kla, png_mcp_saver },
};

void png_saver(program_arguments args, PixelMap *pix) {
  png_savers.at(args.input_format)(args, pix);
}

std::map<file_format, file_loader_fun_ptr> file_loaders{
 { file_format_aas, aas_loader },
 { file_format_art, art_loader },
 { file_format_fcp, fcp_loader },
 { file_format_kla, kla_loader },
 { file_format_png, png_loader },
};

std::map<file_format, file_saver_fun_ptr> file_savers{
 { file_format_aas, aas_saver },
 { file_format_art, art_saver },
 { file_format_fcp, fcp_saver },
 { file_format_kla, kla_saver },
 { file_format_png, png_saver },
};

}  // anonymous namespace

void PixelMapDeleter::operator()(PixelMap* pix) {
  delete_pixel_map(pix);
}

void convert_file(program_arguments args) {
  file_loader_fun_ptr file_loader = file_loaders.at(args.input_format);
  file_saver_fun_ptr file_saver = file_savers.at(args.output_format);

  fs::path output_file = args.output_file;
  if (args.force && file_exists(output_file)) {
    unlink_file(output_file);
  }

  PixelMapPtr pix = file_loader(args);
  file_saver(args, pix.get());
}

void fail(const std::string& msg) {
  std::cout << " failed!" << std::endl;
  std::cerr << "Error: " << msg << std::endl;
  exit(1);
}
