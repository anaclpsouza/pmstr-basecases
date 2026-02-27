// #include <iostream>
// #include <vector>
// #include <algorithm>
// #include <map>

// #include "Operation.h"
// #include "KTNS.h"

// using namespace std;

// extern int m; // numero de maquinas
// extern int o; // numero de operacoes
// extern int t; // numero de conjuntos de ferramentas
// extern int c; // capacidade do magazine

// int setupTime(vector<vector<Operation>> maquina)
// {
//     cout << "Calculando setups para máquina com " << maquina.size() << " operações..." << endl;
//     int setups = 0;

//     int u = 0; // quantidade de ferramentas atualmente carregadas
//     vector<int> carregados(t, 0);
//     vector<vector<int>> matriz(t, vector<int>(maquina.size())); // matriz de presença de ferramentas
//     vector<vector<int>> prioridades(t, vector<int>(maquina.size()));
//     vector<int> setsSize(t);

//     for (Operation &op : maquina)
//     {
//         cout << "Tarefa: " << op.idJob << ", Operação: " << op.idOp << ", ToolSetID: " << op.toolSetId + 1
//              << ", ToolSetSize: " << op.toolSetSize << endl;
//     }
    
//     // preenche a matriz de presença de ferramentas para a máquina atual e registra os tamanhos dos conjuntos
//     for (int i = 0; i < maquina.size(); ++i)
//     {
//         matriz[maquina[i].toolSetId][i] = 1; // a matriz da minha
//         setsSize[maquina[i].toolSetId] = maquina[i].toolSetSize;
//     }

//     // Calcula prioridades para cada ferramenta em cada operação (método do Leo)
//     for (unsigned i = 0; i < t; ++i) // conjunto de ferramentas
//     {
//         for (unsigned j = 0; j < maquina.size(); ++j) // operação na máquina
//         {
//             if (matriz[i][j] == 1)
//                 prioridades[i][j] = 0;
//             else
//             {
//                 int proxima = 0;
//                 bool usa = false;
//                 for (unsigned k = j + 1; k < maquina.size(); ++k)
//                 {
//                     ++proxima;
//                     if (matriz[i][k] == 1)
//                     {
//                         usa = true;
//                         break;
//                     }
//                 }
//                 if (usa)
//                     prioridades[i][j] = proxima;
//                 else
//                     prioridades[i][j] = -1;
//             }
//         }
//     }
 
//     // Carrega o máximo possível de ferramentas inicialmente
//     for (int id_op = 0; id_op < maquina.size(); ++id_op)
//     {
//         if (carregados[maquina[id_op].toolSetId] == 0 && u + maquina[id_op].toolSetSize < c)
//         {
//             u += maquina[id_op].toolSetSize;
//             carregados[maquina[id_op].toolSetId] = 1;
//         }
//     }
//     cout << "Ferramentas carregadas inicialmente: " << u << "/" << c << endl;
//     cout << "Sets de ferramentas carregados: ";
//     for (int i = 0; i < t; ++i)
//     {
//         if (carregados[i] == 1)
//             cout << i + 1 << " ";
//     }
//     cout << endl;
//     bool troca = false;
//     // Para cada operação, verifica se é necessário trocar ferramentas
//     for (int i = 0; i < maquina.size(); ++i)
//     {
//         if (carregados[maquina[i].toolSetId] == 0)
//         {
//             u += maquina[i].toolSetSize;
//             carregados[maquina[i].toolSetId] = 1; // carrega a ferramenta necessária para a operação atual
//             troca = true;

//             while (u > c)
//             {
//                 int maior = 0;
//                 int pMaior = -1;
//                 for (unsigned j = 0; j < t; ++j)
//                 {
//                     if (matriz[j][i] != 1)
//                     {
//                         if ((carregados[j] == 1) && (prioridades[j][i] == -1))
//                         {
//                             pMaior = j;
//                             break;
//                         }
//                         else
//                         {
//                             if ((prioridades[j][i] > maior) && carregados[j] == 1)
//                             {
//                                 maior = prioridades[j][i];
//                                 pMaior = j;
//                             }
//                         }
//                     }
//                 }
//                 carregados[pMaior] = 0;
//                 u -= setsSize[pMaior];
//             }
//         }
//         if (troca)
//         {
//             ++setups;
//             troca = false;
//         }
//     }
//     return setups;
// }

// double tardinessTime(vector<Operation> maquina)
// {
//     extern unsigned tempoTroca;
//     double tardiness = 0.0;
//     double tempo = 0.0;

//     for (int i = 0; i < maquina.size(); ++i) // operacoes na maquina
//     {
//         if (tempo < maquina[i].releaseTime) // vê se a operação já foi liberada
//             tempo = +(tempo - maquina[i].releaseTime);

//         tempo += maquina[i].processingTime; // processa a operacao
//         if (tempo > maquina[i].dueDate)     // verifica se houve atraso
//             tardiness += maquina[i].dueDate - tempo;
//     }

//     return tardiness;
// }
