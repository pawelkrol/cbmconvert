Name:           cbmconvert
Version:        1.0.0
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
Studio, FacePainter, KoalaPainter, and PNG files. Conversions
between Commodore 64 & PNG graphic formats are performed using
one of the available colour palettes: Colodore, Pepto, VICE.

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
* Sat Sep 06 2025 Pawel Krol <djgruby@gmail.com>
- Initial release providing conversion utilities for various
hires and multicolour file formats as well as PNG files.
