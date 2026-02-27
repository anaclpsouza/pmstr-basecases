#ifndef OBJECTIVEFUNCTION_H
#define OBJECTIVEFUNCTION_H
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include "Operation.h"

using namespace std;

extern int m; // numero de maquinas
extern int o; // numero de operacoes
extern int t; // numero de conjuntos de ferramentas
extern int c; // capacidade do magazine

double objectiveFunction(std::vector<std::vector<Operation>>& maquina, std::map<int, double> tempo_final, std::vector<Operation> vetOperacoes)
{
    std::cout << "[DEBUG] Iniciando objectiveFunction" << std::endl;
    if (maquina.empty()) {
        std::cout << "[DEBUG] Lista de maquinas vazia." << std::endl;
        return 0.0;
    }

    double wd = 1.0;  // Peso do atraso
    double ws = 1.0;  // Peso da troca
    double tau = 1.0; // Tempo de troca (1 hora)

    int setups = 0;
    double tardiness = 0.0;
    vector<double> tempo(maquina.size(), 0.0);

    vector<int> u(maquina.size(), 0); // quantidade de ferramentas atualmente carregadas
    vector<vector<int>> carregados(maquina.size(), vector<int>(t, 0));
    vector<vector<int>> matriz(t, vector<int>(maquina.size())); // matriz de presença de ferramentas
    vector<vector<int>> prioridades(t, vector<int>(maquina.size())); 
    vector<int> setsSize(t);

    std::cout << "[DEBUG] Preenchendo matriz de presença de ferramentas e tamanhos dos conjuntos" << std::endl;
    
    for (int j = 0; j< o; ++j){
        matriz[vetOperacoes[j].toolSetId][j] = 1;
    }
    
    
    // for (int i = 0; i < m; ++i)
    // {
    //     for (int j = 0; j < maquina[i].size(); j++)
    //     {
    //         matriz[maquina[i][j].toolSetId][i] = 1; // a matriz da minha
    //         setsSize[maquina[i][j].toolSetId] = maquina[i][j].toolSetSize;
    //         std::cout << "[DEBUG] maquina[" << i << "][" << j << "]: toolSetId=" << maquina[i][j].toolSetId << ", toolSetSize=" << maquina[i][j].toolSetSize << std::endl;
    //     }
    // }

    std::cout << "[DEBUG] Calculando prioridades para cada ferramenta em cada operação" << std::endl;

    for (int i = 0; i < maquina.size(); ++i) {
        for (int j = 0; j < maquina[i].size(); j++)
        {
            Operation op = maquina[i][j];
            
        }
        
    }


    for (unsigned i = 0; i < t; ++i) // conjunto de ferramentas
    {
        for (unsigned j = 0; j < o; ++j) // operação na máquina
        {
            if (matriz[i][j] == 1)
                prioridades[i][j] = 0;
            else
            {
                int proxima = 0;
                bool usa = false;
                for (unsigned k = j + 1; k < maquina.size(); ++k)
                {
                    ++proxima;
                    if (matriz[i][k] == 1)
                    {
                        usa = true;
                        break;
                    }
                }
                if (usa)
                    prioridades[i][j] = proxima;
                else
                    prioridades[i][j] = -1;
            }
            std::cout << "[DEBUG] prioridade[" << i << "][" << j << "] = " << prioridades[i][j] << std::endl;
        }
    }

    std::cout << "[DEBUG] Carregando ferramentas inicialmente" << std::endl;
    for (int id_maq = 0; id_maq < maquina.size(); ++id_maq)
    {
        for (int i = 0; i < maquina[id_maq].size(); i++)
        {
            if (carregados[id_maq][maquina[id_maq][i].toolSetId] == 0 && u[id_maq] + maquina[id_maq][i].toolSetSize < c)
            {
                u[id_maq] += maquina[id_maq][i].toolSetSize;
                carregados[id_maq][maquina[id_maq][i].toolSetId] = 1;
                std::cout << "[DEBUG] Máquina " << id_maq << ": carregando toolSetId " << maquina[id_maq][i].toolSetId << ", u = " << u[id_maq] << std::endl;
            }
        }
    }
    
    std::cout << "[DEBUG] Processando máquinas e operações" << std::endl;
    int max_op = 0;
    for (int i=0; i< maquina.size();++i)
    {
        if (maquina[i].size()>max_op)
        max_op = maquina[i].size();
    }
    for (int j = 0; j < max_op; ++j) 
    {
        if (!maquina[j].empty())
        {
            for (int i = 0; i < maquina.size(); i++) // máquinas
            {
                if (j > maquina[i].size())
                    continue;
                int idJob = maquina[i][j].idJob;
                std::cout << "[DEBUG] Operação: i=" << i << ", j=" << j << ", idJob=" << idJob << std::endl;
                bool troca = false;
                if (carregados[i][maquina[i][j].toolSetId] == 0)
                {
                    u[i] += maquina[i][j].toolSetSize;
                    carregados[i][maquina[i][j].toolSetId] = 1; // carrega a ferramenta necessária para a operação atual
                    troca = true;
                    std::cout << "[DEBUG] Troca de ferramenta: Máquina " << j << ", toolSetId=" << maquina[i][j].toolSetId << ", u=" << u[j] << std::endl;
                    while (u[i] > c)
                    {
                        int maior = 0;
                        int pMaior = -1;
                        for (unsigned k = 0; k < t; ++k)
                        {
                            if (matriz[k][maquina[i][j].idOp] != 1) // matriz de ferramentas
                            {
                                if ((carregados[i][k] == 1) && (prioridades[k][maquina[i][j].idOp] == -1))
                                {
                                    pMaior = k;
                                    break;
                                }
                                else
                                {
                                    if ((prioridades[k][i] > maior) && carregados[i][k] == 1)
                                    {
                                        maior = prioridades[k][i];
                                        pMaior = k;
                                    }
                                }
                            }
                        }
                        carregados[i][pMaior] = 0;
                        u[i] -= setsSize[pMaior];
                        std::cout << "[DEBUG] Removendo toolSetId " << pMaior << " de máquina " << j << ", u=" << u[j] << std::endl;
                    }
                }
                if (troca) {
                    ++setups;
                    std::cout << "[DEBUG] Setup realizado. Total setups=" << setups << std::endl;
                }
                double tempoMin = 0.0;
                if (tempo_final[idJob] > 0)
                {
                    tempoMin = tempo_final[idJob];
                }
                tempo[j] = std::max({tempo[j], tempoMin, (double)maquina[i][j].releaseTime});
                std::cout << "[DEBUG] tempo[j] após max = " << tempo[j] << std::endl;
                tempo[j] += maquina[i][j].processingTime; // processa a operação (adiciona o processing time)
                std::cout << "[DEBUG] tempo[j] após processamento = " << tempo[j] << std::endl;
                if (troca) {
                    tempo[j] += tau;
                    std::cout << "[DEBUG] tempo[j] após troca = " << tempo[j] << std::endl;
                }
                tempo_final[idJob] = tempo[j];
                std::cout << "[DEBUG] tempo_final[idJob] = " << tempo_final[idJob] << std::endl;
                if (tempo[j] > maquina[i][j].dueDate)
                {
                    double atraso = tempo[j] - maquina[i][j].dueDate;
                    tardiness += atraso;
                    std::cout << "[DEBUG] Atraso detectado: tempo[j]=" << tempo[j]
                              << ", dueDate=" << maquina[i][j].dueDate
                              << ", atraso=" << atraso << std::endl;
                    std::cout << "[DEBUG] Tardiness incrementado: " << atraso << ", total tardiness=" << tardiness << std::endl;
                }
            }
        }
    }

    std::cout << "[DEBUG] Tardiness final: " << tardiness << std::endl;
    double resultado = (wd * tardiness) + (ws * tau * setups);
    std::cout << "[DEBUG] Resultado final: " << resultado << std::endl;
    return resultado;
}
#endif