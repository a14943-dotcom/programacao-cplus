#include <iostream>
#include <list>
#include <string>

using namespace std;

list<string> pedidos;

string numeros[10] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "10"};

string pratos[10] = {
    "Big Arch Bacon",
    "Big Tasty Bacon Single",
    "Big Tasty Bacon Double",
    "McCrispy Hot Honey",
    "McRoyal Bacon Single",
    "McRoyal Bacon Double",
    "McChicken",
    "CBO",
    "Big Mac",
    "Double Cheeseburger"
};

// Novo pedido: o prato entra no FIM da lista
void novoPedido() {
    string escolha;

    cout << "\n------ MENU ------\n";
    for (int i = 0; i < 10; i++) {
        cout << i + 1 << " - " << pratos[i] << "\n";
    }
    cout << "0 - Voltar\n";
    cout << "R: ";
    cin >> escolha;

    if (escolha == "0") {
        return;
    }

    // procura o numero escolhido
    for (int i = 0; i < 10; i++) {
        if (escolha == numeros[i]) {
            pedidos.push_back(pratos[i]);
            cout << "Pedido adicionado: " << pratos[i] << "\n";
            return;
        }
    }

    cout << "Prato invalido.\n";
}

// Pedido satisfeito: sai o PRIMEIRO da lista (FIFO)
void pedidoSatisfeito() {
    if (pedidos.empty()) {
        cout << "\nNao ha pedidos em espera.\n";
    } else {
        cout << "\nChef: o prato " << pedidos.front() << " esta pronto!\n";
        pedidos.pop_front();
    }
}

void verPedidos() {
    if (pedidos.empty()) {
        cout << "\nLista vazia.\n";
    } else {
        cout << "\nPedidos em espera:\n";
        int posicao = 1;
        for (string prato : pedidos) {
            cout << posicao << " - " << prato << "\n";
            posicao++;
        }
    }
}

int main() {
    string opcao;

    while (opcao != "0") {
        cout << "\n====== MC DONALD'S ======\n";
        cout << "1 - Novo Pedido\n";
        cout << "2 - Pedido Satisfeito\n";
        cout << "3 - Ver Lista de Pedidos\n";
        cout << "0 - Sair do Programa\n";
        cout << "R: ";
        cin >> opcao;

        if (opcao == "1") {
            novoPedido();
        } else if (opcao == "2") {
            pedidoSatisfeito();
        } else if (opcao == "3") {
            verPedidos();
        } else if (opcao == "0") {
            cout << "Programa encerrado.\n";
        } else {
            cout << "Opcao invalida.\n";
        }
    }

    return 0;
}