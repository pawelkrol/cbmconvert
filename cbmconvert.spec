Name:           cbmconvert
Version:        1.2.0
Release:        1
Summary:        A versatile CBM graphics file converter

License:        MIT
URL:            https://github.com/pawelkrol/cbmconvert
Source0:        https://github.com/pawelkrol/%{name}/archive/refs/tags/%{name}-%{version}.tar.gz

BuildRequires:  boost-devel libcbmgfx libpng libpng-devel
Requires:       boost-devel libcbmgfx libpng

%description
A versatile suite of tools providing conversion utilities for
various Commodore 64 graphic formats: Advanced Art Studio, Art
Studio, FacePainter, FLI Designer, Fun Painter, Gunpaint,
KoalaPainter, and PNG files. Conversions between Commodore 64
and PNG graphic formats are performed using one of the
available colour palettes: Colodore, PALette 6569R5, Pepto,
VICE.

%global debug_package %{nil}
%prep
%autosetup

%build
%make_build

%install
%make_install DESTDIR=%{buildroot}
find %{buildroot} -name '*.la' -exec rm -f {} ';'

%{?ldconfig_scriptlets}

%files
%{_bindir}/%{name}

%changelog
* Sat Sep 27 2025 Pawel Krol <djgruby@gmail.com> - 1.2.0-1
- Add support for new colour palette: PALette 6569R5 by Groepaz.

* Tue Sep 23 2025 Pawel Krol <djgruby@gmail.com> - 1.1.0-1
- Add conversion methods for FLI Designer, Fun Painter, and
Gunpaint file formats into PNG files.

* Sat Sep 06 2025 Pawel Krol <djgruby@gmail.com> - 1.0.0-1
- Initial release providing conversion utilities for various
hires and multicolour file formats as well as PNG files.
