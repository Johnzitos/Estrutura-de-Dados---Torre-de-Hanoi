#include <iostream>
#include <string>


using namespace std;

struct Pilha {
    
    int* elementos;
    int topo;
    int capacidade;

    Pilha(int cap) {
        capacidade = cap;
        elementos = new int[capacidade]();
        topo = -1;
    }

    ~Pilha() {
        delete[] elementos;
    }

    void push(int val) {
        if (topo >= capacidade - 1) {
            cout << "Erro: Capacidade da pilha atingida (Overflow).\n";
            return;
        }
        topo++;
        elementos[topo] = val;
    }

    int pop() {
        if (topo == -1) {
            cout << "Erro: A pilha esta vazia (Underflow).\n";
            return -1;
        }
        int val = elementos[topo];
        elementos[topo] = 0;
        topo--;
        return val;
    }

    void mostrar() const {
        for (int i = topo; i >= 0; i--) {
            cout << elementos[i] << " ";
        }
        cout << "\n";
    }

};



int main(){
int opcao;
Pilha historico(100); // Pilha para armazenar o histórico de comandos
while (cin >> opcao && opcao != 0) {
    switch (opcao) {
    case 1: {
        int acao;
        cin >> acao;
        historico.push(acao);
       
        break;  
    }
    case 2: {
        int ultimaAcao = historico.pop();
        if (ultimaAcao != -1) {
            cout << ultimaAcao << "\n";

        }
        break;
    }
    case 3: {
        historico.mostrar();
        break;
    }
    case 0: {
        break;
    }
    default: {
        break;
    }

    }
    }while(opcao != 0);
    
    
    return 0;
    }
