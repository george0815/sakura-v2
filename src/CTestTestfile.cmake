# CMake generated Testfile for 
# Source directory: /home/Hunter/Documents/Github/sakura-v2/src
# Build directory: /home/Hunter/Documents/Github/sakura-v2/src
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test("CPUTests" "/home/Hunter/Documents/Github/sakura-v2/src/cpu_tests")
set_tests_properties("CPUTests" PROPERTIES  _BACKTRACE_TRIPLES "/home/Hunter/Documents/Github/sakura-v2/src/CMakeLists.txt;95;add_test;/home/Hunter/Documents/Github/sakura-v2/src/CMakeLists.txt;0;")
subdirs("_deps/ftxui-build")
subdirs("_deps/i18ncpp-build")
subdirs("_deps/sdl3-build")
