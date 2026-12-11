mkdir build
cd build
cmake -DCMAKE_INSTALL_PREFIX=/usr ..   or  cmake ..
make

# instalacja z katalogu build
sudo cmake --build . --target install
sudo cmake --build . --target uninstall

cmake --build ./build --target clean
