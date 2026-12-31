gcc -fopenmp FILE.c -o NAME
./NAME

mpicc p7.c -o p7
mpirun -np 4 ./p7