// Cramer.cpp - P4: regra de Cramer e criterio de ruptura.
// d_i = det(C_i)/det(C), amplitude a*d_i, alerta de 3 cm, residuo ||C d - v|| e valor
// critico a_crit = 3 / max|d_i|. Para o a_crit, acrescente o campo em Resultado
#include "Cramer.h"

#include <cmath>
#include <limits>

static Matriz trocaColuna(const Matriz& C, const Vetor& v, int col){
    Matriz Ci = C;
    for (int i=0; i < C.n; i++){
        Ci(i,col) = v[i];
    }
    return Ci;
}

static double residuoInfinito(const Matriz& C, const Vetor& d, const Vetor& v){
    double maior = 0.0;
    for (int i=0; i<C.n; i++){
        double r = -v[i];
        for (int j=0; j<C.n; j++){
            r+=C(i,j)*d[j];
        }
        if(std::fabs(r)>maior){
            maior = std::fabs(r);
        }
    }
    return maior;
}

Resultado resolverCramer(const Sistema& s, FuncaoDet det, const std::string& nomeMetodo){
    Resultado r;
    r.metodo = nomeMetodo;

    const int n = s.n;
    if (n<0 || s.C.n!=n || s.v.tamanho()!=n){
        r.mensagem = "dimensoes inconsistentes entre n, C e v";
        return r;
    }

    r.d = Vetor(n);
    r.amplitude = Vetor(n);
    bool singular = false;
    r.detC = det(s.C, r.operacoes, singular);

    if(singular){
        r.singular = true;
        r.mensagem = "det(C)=0: sistema singular, nao conseguiremos aplicar Cramer";
        return r;
    }

    double maxD = 0.0;
    for (int i=0; i<n; i++){
        const double detCi=det(trocaColuna(s.C, s.v, i), r.operacoes, singular);
        r.d[i] = detCi/r.detC;
        r.amplitude[i] = s.a * r.d[i];
        r.operacoes += 2;

        if(std::fabs(r.d[i])>maxD) maxD = std::fabs(r.d[i]);
        if (std::fabs(r.amplitude[i]) > r.maxAmplitude) r.maxAmplitude = std::fabs(r.amplitude[i]);

    }

    r.rompe = r.maxAmplitude > LIMITE_AMPLITUDE;
    if(maxD==0.0) r.aCritico = std::numeric_limits<double>::infinity();
    else r.aCritico = LIMITE_AMPLITUDE/maxD;

    r.residuo = residuoInfinito(s.C, r.d, s.v);
    r.sucesso=true;
    return r;
}