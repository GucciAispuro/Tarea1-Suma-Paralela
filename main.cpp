#include <iostream>
#include <vector>
#include <omp.h>    
#include <cstdio>   

#define N 1000      
#define chunk 100   

int main() {
    std::vector<float> A(N), B(N), R(N);
    int i;

    for (i = 0; i < N; i++) {
        A[i] = i * 1.5;         
        B[i] = (i + 1) * 2.3;  
    }

    std::cout << "Iniciando la suma de arreglos en paralelo...\n" << std::endl;

    #pragma omp parallel for \
        shared(A, B, R) private(i) \
        schedule(static, chunk)
    for (i = 0; i < N; i++) {
        R[i] = A[i] + B[i];

        if (i % chunk == 0) {
            printf("Hilo %d trabajando en el indice %d\n", omp_get_thread_num(), i);
        }
    }

    std::cout << "\nSuma completada con éxito.\n" << std::endl;

    std::cout << "Resultados (Primeros 10 elementos):" << std::endl;
    std::cout << "Arreglo A | Arreglo B | Resultado R (Suma)" << std::endl;
    std::cout << "------------------------------------------" << std::endl;
    for (i = 0; i < 10; i++) {
        printf("%8.2f + %8.2f = %8.2f\n", A[i], B[i], R[i]);
    }

    return 0;
}