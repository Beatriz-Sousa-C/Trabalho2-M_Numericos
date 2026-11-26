
#include "Gauss.h"
#include <cmath>

using namespace std;

double detGauss(const Matriz& A, long long& operacoes, bool& singular){
    int n = A.n;
    singular = false;
    if (n==0) return 1;

    Matriz M = A;

    double maior = 0.0;
    
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(fabs(M(i, j))> maior){
                maior = fabs(M(i,j));
            }
        }
    }

    double tolerancia = 1e-12 * maior;

    double det =1;

    for(int k=0; k<n; k++){
        int linha_pivo =k;

        for(int i= k+1; i<n; i++){
            if (fabs(M(i, k)) > fabs(M(linha_pivo, k))) {
                linha_pivo = i;
            }
        }

        if(fabs(M(linha_pivo, k)) <= tolerancia){
            singular = true;
            return 0.0;
        }

        if(linha_pivo!=k){
            for(int j=0; j<n; j++){
                double temp =  M(k, j);
                M(k, j) = M(linha_pivo, j);
                M(linha_pivo, j) = temp;
            }
            det = -det;
            }
            
            det = det * M(k, k);
            operacoes = operacoes + 1;
            
            for (int i = k + 1; i < n; i++) {
            double m = M(i, k) / M(k, k); 
            operacoes = operacoes + 1;
            
            for (int j = k + 1; j < n; j++) {
                M(i, j) = M(i, j) - m * M(k, j);
                operacoes = operacoes + 2;  

            }

        }
         
    }
    return det;
}