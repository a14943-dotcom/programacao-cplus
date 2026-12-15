#include <iostream>
#include <list>

using namespace std;

list<string> pedido = {};

void menu () {

    int pedido_usuario;

    cout << "====== MC DONALD'S ======";
    
    cout << "\n------ MENU ------\n";
    cout << "\n1- Big Arch Bacon";
    cout << "\n-----------------------------\n";

    cout << "2- Big Tasty Bacon Single";
    cout << "\n-----------------------------\n";

    cout << "3- Big Tasty Bacon Double";
    cout << "\n-----------------------------\n";

    cout << "4- McCrispy Hot Honey";
    cout << "\n-----------------------------\n";

    cout << "5- McRoyal Bacon Single";
    cout << "\n-----------------------------\n";

    cout << "6- McRoyal Bacon Double";
    cout << "\n-----------------------------\n";

    cout << "7- McCrispy Hot Honey";
    cout << "\n-----------------------------\n";

    cout << "8- CBO";
    cout << "\n-----------------------------\n";

    cout << "9- Big Mac";
    cout << "\n-----------------------------\n";

    cout << "10- Double Cheeseburger";
    cout << "\n-----------------------------\n";

    cout << "\n================================\n";

    for (int i = 0; i <= 2; i++) {
        cout << "\nPreciso que me diga o seu pedido.\n";
        cout << "0 = Sair do Programa.\n";
        cout << "R: ";
        cin >> pedido_usuario;

        if (pedido_usuario == 0) {
            break;
        }
        switch (pedido_usuario) {
            case 1: 
                cout << "ola";
                break;
        }
    }
}

int main() {

    menu();
    
    return 0;
}