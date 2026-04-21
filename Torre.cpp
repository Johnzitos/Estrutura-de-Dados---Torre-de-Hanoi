#include <iostream>
#include <string>
#include <cctype>

using namespace std;

#define DISKS_LIMIT 6


struct Stack {
    int* disks;
    int top;
    char id;

  
    Stack(char identifier) {
        disks = new int[DISKS_LIMIT]();
        top = -1;
        id = identifier;
    }

    ~Stack() {
        delete[] disks;
    }

    void push(int val) {
        if (top >= DISKS_LIMIT - 1) {
            cout << "Erro: Capacidade maxima da torre atingida (Overflow).\n";
            return;
        }
        top++;
        disks[top] = val;
    }

    int pop() {
        if (top == -1) {
            cout << "Erro: A torre esta vazia (Underflow).\n";
            return -1;
        }
        int val = disks[top];
        disks[top] = 0;
        top--;
        return val;
    }

    int peek() const {
        if (top == -1) return -1;
        return disks[top];
    }
};

void showTowerSlice(int spaces, int blocks, int sliceLevel) {
    string space(spaces, ' ');
    if (sliceLevel == 0) {
        cout << space << " | " << space;
    } else {
        string block(blocks, '#');
        cout << space << block << sliceLevel << block << space;
    }
}

void displayTowers(const Stack& A, const Stack& B, const Stack& C) {
    cout << "\n=========================================\n";
    cout << "             TORRES DE HANOI             \n";
    cout << "=========================================\n\n";

    for (int i = DISKS_LIMIT - 1; i >= 0; i--) {
        int valA = (A.top >= i) ? A.disks[i] : 0;
        showTowerSlice(DISKS_LIMIT - valA, valA, valA);
        cout << "   ";
        
        int valB = (B.top >= i) ? B.disks[i] : 0;
        showTowerSlice(DISKS_LIMIT - valB, valB, valB);
        cout << "   ";

        int valC = (C.top >= i) ? C.disks[i] : 0;
        showTowerSlice(DISKS_LIMIT - valC, valC, valC);
        cout << "\n";
    }
    
    string baseSpace(DISKS_LIMIT, ' ');
    cout << baseSpace << " A " << baseSpace << "   " 
         << baseSpace << " B " << baseSpace << "   " 
         << baseSpace << " C " << baseSpace << "\n\n";
}

int main() {
    Stack towerA('A'), towerB('B'), towerC('C');

    for (int i = DISKS_LIMIT; i >= 1; i--) {
        towerA.push(i);
    }

    int movimentos = 0;

    while (true) {
        displayTowers(towerA, towerB, towerC);

        if (towerB.top == DISKS_LIMIT - 1 || towerC.top == DISKS_LIMIT - 1) {
            cout << ">>> PARABENS! Voce resolveu em " << movimentos << " movimentos! <<<\n";
            break;
        }

        char inputOrigem, inputDestino;
        
        cout << "--- ETAPA 1: PEGAR DISCO ---\n";
        cout << "Selecione a torre de origem (A, B, C) ou S para sair: ";
        cin >> inputOrigem;
        inputOrigem = toupper(inputOrigem);
        
        if (inputOrigem == 'S') {
            cout << "Jogo encerrado pelo usuario.\n";
            break;
        }

        Stack* origem = (inputOrigem == 'A') ? &towerA : (inputOrigem == 'B') ? &towerB : (inputOrigem == 'C') ? &towerC : nullptr;
        
        if (!origem) {
            cout << "Torre invalida. Tente novamente.\n";
            continue;
        }

        if (origem->top == -1) {
            cout << "A torre de origem esta vazia. Operacao rejeitada.\n";
            continue;
        }

        cout << "--- ETAPA 2: COLOCAR DISCO ---\n";
        cout << "Selecione a torre de destino (A, B, C): ";
        cin >> inputDestino;
        inputDestino = toupper(inputDestino);

        Stack* destino = (inputDestino == 'A') ? &towerA : (inputDestino == 'B') ? &towerB : (inputDestino == 'C') ? &towerC : nullptr;

        if (!destino || origem == destino) {
            cout << "Destino invalido. Operacao rejeitada.\n";
            continue;
        }

        int discoOrigem = origem->peek();
        int discoDestino = destino->peek();

        if (discoDestino == -1 || discoOrigem < discoDestino) {
            int discoMovido = origem->pop();
            destino->push(discoMovido);
            movimentos++;
        } else {
            cout << ">>> MOVIMENTO INVALIDO: Nao eh permitido colocar um disco maior sobre um menor! <<<\n";
        }
    }

    return 0;
}