#include <iostream>
#include <list>

using namespace std;

int funcaoLista (int n1, int n2) {
    list<int> numero = {};
    int soma = 0;

    for (int i = n1; i <= n2; i++) {
        numero.push_back(i);
        i += 1;
        soma = soma + ( i - 1 );

        if (i < 0) {
            numero.push_back(i);
            i -= 1;
            soma = soma - ( i - 1);
        }
    }
   
    /*for (int num : numero) {
       cout << num << endl; 
    }*/
    
    cout << "\nO resultado dos numeros que estao na minha lista é: " << soma << endl;

    return 0;
}

int main() {
    int num1, num2;

    cout << "Preciso que me digas 2 numeros" << endl;
    cout << "N#1: ";
    cin >> num1;
    cout << "N#2: ";
    cin >> num2;
    
    funcaoLista(num1, num2);

    
    return 0;
}  