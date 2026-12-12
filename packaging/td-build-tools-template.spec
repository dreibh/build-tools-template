Name: td-build-tools-template
Version: 0.2.0
Release: 1
Summary: Build-Tools template metapackage
Group: Applications/System
License: GPL-3.0-or-later
URL: https://www.nntb.no/~dreibh/build-tools-template/
Source: https://www.nntb.no/~dreibh/build-tools-template/download/%{name}-%{version}.tar.xz

AutoReqProv: on
BuildRequires: cmake
BuildRequires: gcc
BuildRequires: gcc-c++
BuildRequires: gettext
BuildRequires: pkgconfig

Requires: %{name}-libexamplelibrary = %{version}-%{release}
Requires: %{name}-example-programs = %{version}-%{release}
Requires: %{name}-example-scripts = %{version}-%{release}
Recommends: %{name}-libexamplelibrary-devel = %{version}-%{release}

%description
This is a metapackage to install the simple example programs, scripts, and
files built and packaged by Build-Tools.


%prep
%setup -q


%build
export CFLAGS="%{optflags} -ffat-lto-objects"
export CXXFLAGS="%{optflags} -ffat-lto-objects"
export LDFLAGS="%{build_ldflags}"
%cmake \
   -DCMAKE_INSTALL_PREFIX=/usr \
   -DWITH_STATIC_LIBRARIES=ON \
   -DWITH_SHARED_LIBRARIES=ON \
   -DWITH_I18N=ON \
   -DWITH_LIBEXAMPLELIBRARY=ON \
   -DWITH_EXAMPLE_PROGRAM1=ON \
   -DWITH_EXAMPLE_PROGRAM2=ON \
   -DWITH_EXAMPLE_SCRIPT1=ON \
   -DWITH_EXAMPLE_SCRIPT2=ON \
   -DWITH_EXAMPLES=ON
%cmake_build


%install
%cmake_install
%find_lang example-program1
%find_lang example-program2
cat example-program1.lang example-program2.lang >example-programs.lang
%find_lang example-script1
%find_lang example-script2
cat example-script1.lang example-script2.lang >example-scripts.lang

# ====== Apply shebang fix for scripts ======================================
for directory in %{_bindir} ; do
   find "%{buildroot}/$directory" -type f -exec sed -i \
      -e 's|^#!/usr/bin/env bash|#!/usr/bin/bash|' \
      -e 's|^#!/usr/bin/env python3|#!/usr/bin/python3|' \
      -e 's|^#!/usr/bin/env Rscript|#!/usr/bin/Rscript|' \
      {} +
done
# ===========================================================================


%files


%package libexamplelibrary
Summary: Example library
Group: System Environment/Libraries

%description libexamplelibrary
This is a simple example library to be built and packaged by Build-Tools.
This package provides the shared runtime library.

%files libexamplelibrary
%{_libdir}/libexamplelibrary.so.*

%post libexamplelibrary -p /sbin/ldconfig

%postun libexamplelibrary -p /sbin/ldconfig


%package libexamplelibrary-devel
Summary: Development files for example library
Group: Development/Libraries
Requires: %{name}-libexamplelibrary = %{version}-%{release}

%description libexamplelibrary-devel
This is a simple example library to be built and packaged by Build-Tools.
This package provides the header files, static library, and pkg-config
metadata for the library.

%files libexamplelibrary-devel
%dir %attr(0755, root, root) %{_includedir}/example
%{_includedir}/example/example-library.h
%{_libdir}/libexamplelibrary.so
%{_libdir}/libexamplelibrary.a
%{_libdir}/pkgconfig/libexamplelibrary.pc


%package example-programs
Summary: Build-Tools example programs
Group: Applications/System
Requires: %{name}-libexamplelibrary = %{version}-%{release}

%description example-programs
These are simple example programs and files to be built and packaged by
Build-Tools.

%files example-programs -f example-programs.lang
%{_bindir}/example-program1
%{_bindir}/example-program2
%{_datadir}/bash-completion/completions/example-program1
%{_datadir}/bash-completion/completions/example-program2
%{_mandir}/man1/example-program1.1*
%{_mandir}/man1/example-program2.1*
%dir %attr(0755, root, root) %{_datadir}/doc/build-tools-template
%dir %attr(0755, root, root) %{_datadir}/doc/build-tools-template/examples
%{_datadir}/doc/build-tools-template/examples/example-file1.txt


%package example-scripts
Summary: Build-Tools example scripts
Group: Applications/System
BuildArch: noarch
Requires: gettext-runtime
Requires: python3

%description example-scripts
These are simple example scripts and files to be built and packaged by
Build-Tools.

%files example-scripts -f example-scripts.lang
%{_bindir}/example-script1
%{_bindir}/example-script2
%{_datadir}/bash-completion/completions/example-script1
%{_datadir}/bash-completion/completions/example-script2
%{_mandir}/man1/example-script1.1*
%{_mandir}/man1/example-script2.1*
%dir %attr(0755, root, root) %{_datadir}/doc/build-tools-template
%dir %attr(0755, root, root) %{_datadir}/doc/build-tools-template/examples
%{_datadir}/doc/build-tools-template/examples/example-file2.jpeg


%changelog
* Sat Dec 12 2026 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.2.0-1
- New upstream release.
* Fri Jul 31 2026 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.1.4-1
- New upstream release.
* Fri Jun 12 2026 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.1.3-1
- New upstream release.
* Sat Apr 25 2026 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.1.2-1
- New upstream release.
* Tue Dec 09 2025 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.1.1-1
- New upstream release.
* Fri Nov 28 2025 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.1.0-1
- New upstream release.
* Fri Dec 13 2024 Thomas Dreibholz <thomas.dreibholz@gmail.com> - 0.0.0
- New upstream release.
* Mon Jun 17 2024 Thomas Dreibholz <dreibh@simula.no> - 0.0.0~alpha0
- Created RPM package.
