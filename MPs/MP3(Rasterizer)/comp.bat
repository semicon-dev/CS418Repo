ECHO "Begin Test Compiling . . ." 
@g++ -o ./outputs/run.out main.cpp ./libs/uselibpng.cpp parse.cpp draw.cpp operations.cpp -lpng
ECHO "Compilation Done"
