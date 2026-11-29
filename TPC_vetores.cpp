#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> numeros;
    
    int num;
    int soma = 0;

    cout << "Diga me varios numeros em sequencia: " << endl;
    cout << "Digite 0 para fechar o programa." << endl;
    cout << "Sua resposta: ";

     do {
        cin >> num;
        cout << "Numero: " << num << endl;
        soma = soma + num;

        if (num != 0) {
            numeros.push_back(num);
        }

    } while (num != 0);

    cout << "\nA soma dos numeros e: " << soma << endl;

    return 0;
}
