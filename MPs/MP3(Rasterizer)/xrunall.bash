echo "Running tests"
./outputs/run.out ./.tests/rast-gray.txt
./outputs/run.out ./.tests/rast-alpha.txt
./outputs/run.out ./.tests/rast-checkers.txt
./outputs/run.out ./.tests/rast-depth.txt
./outputs/run.out ./.tests/rast-elements.txt
./outputs/run.out ./.tests/rast-gammabox.txt
./outputs/run.out ./.tests/rast-matrix.txt
./outputs/run.out ./.tests/rast-perspective.txt
./outputs/run.out ./.tests/rast-smallgap.txt
./outputs/run.out ./.tests/rast-smoothcolor.txt
./outputs/run.out ./.tests/rast-sRGB.txt
echo "Finished running tests"