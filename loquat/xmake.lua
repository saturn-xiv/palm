add_rules("mode.debug", "mode.release")
set_languages("c++23")

package("tink-cc")
set_homepage("https://github.com/tink-crypto/tink-cc")
set_description("C++ implementation of Tink cryptography library")
add_urls("https://github.com/tink-crypto/tink-cc.git")
add_versions("v3.0.0", "sha256:b48727dbb7fbb5deefedf2683e01e97d674b5351c5c257f6a1d92acd511c03e7")

add_deps("cmake")

on_install(function(package)
  import("package.tools.cmake").install(package, {
    "-DTINK_BUILD_TESTS=OFF",
    "-DCMAKE_CXX_STANDARD=17",
    "-DTINK_USE_INSTALLED_ABSEIL=OFF",
    "-DTINK_USE_INSTALLED_PROTOBUF=OFF",
  })
end)
package_end()

add_requires("tink-cc")

target("loquat")
set_kind("shared")
add_files("src/*.cpp")
add_includedirs("include", { public = true })
add_packages("tink-cc")
