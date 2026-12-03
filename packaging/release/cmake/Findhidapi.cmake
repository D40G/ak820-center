# Some distributions provide only pkg-config metadata, not a CMake config.
find_package(hidapi CONFIG QUIET)
if(NOT TARGET hidapi::hidraw)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(HIDRAW REQUIRED IMPORTED_TARGET hidapi-hidraw)
    add_library(hidapi::hidraw ALIAS PkgConfig::HIDRAW)
endif()
set(hidapi_FOUND TRUE)
