#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm> // Para replace, sort
#include <iomanip>   // Para setw
#include <map>
#include "Operation.h"
#include "KTNS.h"
#include <locale>
#include "ObjectiveFunction.h"

using namespace std;

int m = 0;
int o = 0;
int t = 0;
int c = 0;
unsigned tempoTroca = 0;

int parseHeaderValue(string line)
{
    replace(line.begin(), line.end(), ',', ' ');
    stringstream ss(line);
    ss.imbue(locale("C")); // Força ponto decimal
    string key;
    int value;
    ss >> key >> value;
    return value;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin.imbue(locale("C"));

    string line;

    if (getline(cin, line))
        o = parseHeaderValue(line);
    if (getline(cin, line))
        m = parseHeaderValue(line);
    if (getline(cin, line))
        t = parseHeaderValue(line);
    if (getline(cin, line))
        c = parseHeaderValue(line);

    getline(cin, line);
    getline(cin, line);

    vector<vector<Operation>> maquinas(m); // cada máquina recebe suas operações
    int operacao_global = 0;
    while (getline(cin, line) && !line.empty())
    {
        replace(line.begin(), line.end(), ',', ' ');
        stringstream ss(line);
        ss.imbue(locale("C"));

        int idJob, idOp, toolSetId, toolSetSize;
        double releaseTime, processingTime, dueDate;
        ss >> idJob >> idOp >> releaseTime >> processingTime >> dueDate >> toolSetId >> toolSetSize;

        if (ss)
        {
            Operation op(idJob, idOp, toolSetId - 1, toolSetSize, processingTime, dueDate, releaseTime);
            int maq = operacao_global % m; // round-robin
            maquinas[maq].push_back(op);
            operacao_global++;
        }
    }

    cout << "=== REPRESENTACAO DA INSTANCIA ===" << endl;
    cout << "Global:" << endl;
    cout << "  Machines: " << maquinas.size() << endl;
    cout << "  Capacity: " << c << endl;
    cout << "  Total Operations: " << o << endl;
    cout << endl;

    cout << "DEBUG: m=" << m << " t=" << t << " c=" << c << endl;

    int totalSetups = 0;
    double totalObj = 0.0;

    map<int, double> tempo_final;
    // int setups = setupTime(maquinas[i]);
    double objective = objectiveFunction(maquinas, tempo_final);

    cout << "TOTAL DE SETUPS: " << totalSetups << endl;
    cout << "VALOR OBJETIVO: " << totalObj << endl;

    return 0;
}