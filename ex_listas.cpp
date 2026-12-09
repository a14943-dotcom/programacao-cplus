#include <iostream>
#include <list>

using namespace std;

int main() {
    list<int> num = {};

    int numero;
    int resultado = 1;

    cout << "Diga um numero para meter na minha lista: ";
    cin >> numero;

    for (int i = 1; i <= numero; i++) {
        num.push_back(i);
        cout << i << endl;
    }
   
    for (int numeros : num) {
        resultado *= numeros;
    }
    
    if (numero == 0) {
        resultado = 0;
    }
    
    if (numero < 0) {
        
    } else {
        cout << "\nO resultado dos numeros que estao na minha lista é: " << resultado << endl;
    }
    return 0;
}