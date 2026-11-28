#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Conta {
private:
    string numero;
    string titular;
    double saldo;
    vector<string> historico;

protected:
    void adicionarHistorico(const string& descricao) {
        historico.push_back(descricao);
    }

    void definirSaldo(double novoSaldo) {
        saldo = novoSaldo;
    }

public:
    Conta(const string& numero, const string& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {
        if (saldoInicial > 0.0) {
            adicionarHistorico("Abertura de conta com saldo inicial: R$ " + to_string(saldoInicial));
        } else {
            adicionarHistorico("Abertura de conta.");
        }
    }

    virtual ~Conta() {}

    string getNumero() const { return numero; }
    string getTitular() const { return titular; }

    virtual void depositar(double valor) {
        if (valor <= 0.0) {
            cout << "Erro: O valor do deposito deve ser positivo.\n";
            return;
        }
        saldo += valor;
        adicionarHistorico("Deposito: +R$ " + to_string(valor) + " | Saldo: R$ " + to_string(saldo));
        cout << "Deposito realizado com sucesso!\n";
    }

    virtual bool sacar(double valor) = 0;

    virtual double consultarSaldo() const {
        return saldo;
    }

    virtual void exibirDados() const {
        cout << "Titular: " << titular
             << " | Numero: " << numero
             << " | Saldo: R$ " << saldo;
    }

    void exibirHistorico() const {
        cout << "\n--- Historico de Transacoes (Conta " << numero << ") ---\n";
        if (historico.empty()) {
            cout << "Nenhuma transacao registrada.\n";
            return;
        }
        for (size_t i = 0; i < historico.size(); ++i) {
            cout << " * " << historico[i] << "\n";
        }
    }
};
