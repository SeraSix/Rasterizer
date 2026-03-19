cd Assignment3
mkdir -p build
cd build
cmake ..
make

# Task 1 & 2
./draw ../svg/basic/test4.svg &

./draw ../svg/basic/test6.svg &

# Task 3
./draw ../svg/transforms/robot.svg &

# Task 4
./draw ../svg/basic/test7.svg &

./draw ../svg/mySVG/test2.svg &

# Task 5 & 6
./draw ../svg/texmap &

wait
