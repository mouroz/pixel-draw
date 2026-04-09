if [ $1 = "clean" ]; then
    rm -r build
    mkdir build
    cd build
    cmake ..
    make
elif [ $1 = "quick" ]; then
    cd build
    make
else
    echo "Usage: $0 [clean|quick]"
fi