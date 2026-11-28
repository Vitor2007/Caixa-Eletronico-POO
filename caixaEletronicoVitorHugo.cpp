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

    void adicionarHistorico(const string& descricao) {
        historico.push_back(descricao);
    }

    void definirSaldo(double novoSaldo) {
        saldo = novoSaldo;
    }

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

class ContaCorrente : public Conta {
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(const string& numero, const string& titular, double saldoInicial, double limiteChequeEspecial)
        : Conta(numero, titular, saldoInicial), limiteChequeEspecial(limiteChequeEspecial) {}

    bool sacar(double valor) override {
        if (valor <= 0.0) {
            cout << "Erro: O valor do saque deve ser positivo.\n";
            return false;
        }
        double saldoAtual = consultarSaldo();
        if (valor > saldoAtual + limiteChequeEspecial) {
            cout << "Saldo insuficiente (incluindo cheque especial de R$ " << limiteChequeEspecial << ").\n";
            adicionarHistorico("Tentativa de saque falhou: R$ " + to_string(valor));
            return false;
        }

        double novoSaldo = saldoAtual - valor;
        definirSaldo(novoSaldo);

        string obs = (novoSaldo < 0.0) ? " (usando cheque especial)" : "";
        adicionarHistorico("Saque (CC): -R$ " + to_string(valor) + obs + " | Saldo: R$ " + to_string(novoSaldo));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void exibirDados() const override {
        cout << "[Conta Corrente] ";
        Conta::exibirDados();
        cout << " | Cheque Especial: R$ " << limiteChequeEspecial << "\n";
    }
};

class ContaPoupanca : public Conta {
private:
    double taxaJuros;

public:
    ContaPoupanca(const string& numero, const string& titular, double saldoInicial, double taxaJuros)
        : Conta(numero, titular, saldoInicial), taxaJuros(taxaJuros) {}

    bool sacar(double valor) override {
        if (valor <= 0.0) {
            cout << "Erro: O valor do saque deve ser positivo.\n";
            return false;
        }
        double saldoAtual = consultarSaldo();
        if (valor > saldoAtual) {
            cout << "Saldo insuficiente na conta poupanca. Saldo atual: R$ " << saldoAtual << "\n";
            adicionarHistorico("Tentativa de saque falhou (Poupanca): R$ " + to_string(valor));
            return false;
        }

        double novoSaldo = saldoAtual - valor;
        definirSaldo(novoSaldo);
        adicionarHistorico("Saque (Poupanca): -R$ " + to_string(valor) + " | Saldo: R$ " + to_string(novoSaldo));
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void aplicarJuros() {
        if (taxaJuros <= 0.0) {
            cout << "Taxa de juros nao configurada ou igual a zero.\n";
            return;
        }
        double saldoAtual = consultarSaldo();
        double rendimento = saldoAtual * taxaJuros;
        double novoSaldo = saldoAtual + rendimento;

        definirSaldo(novoSaldo);
        adicionarHistorico("Aplicacao de juros (" + to_string(taxaJuros * 100.0) + "%): +R$ " +
                           to_string(rendimento) + " | Novo saldo: R$ " + to_string(novoSaldo));
        cout << "Juros aplicados! Rendimento: R$ " << rendimento << "\n";
    }

    void exibirDados() const override {
        cout << "[Conta Poupanca] ";
        Conta::exibirDados();
        cout << " | Taxa de Juros: " << (taxaJuros * 100.0) << "%\n";
    }
};

void limparEntrada() {
    cin.clear();
    cin.ignore(10000, '\n');
}

Conta* buscarConta(const vector<Conta*>& contas, const string& numero) {
    for (size_t i = 0; i < contas.size(); ++i) {
        if (contas[i]->getNumero() == numero) {
            return contas[i];
        }
    }
    return nullptr;
}

int main() {
    vector<Conta*> contas;
    int opcao = 0;

    do {
        cout << "\n================ CAIXA ELETRONICO ================\n";
        cout << "1. Cadastrar Conta Corrente\n";
        cout << "2. Cadastrar Conta Poupanca\n";
        cout << "3. Depositar\n";
        cout << "4. Sacar\n";
        cout << "5. Consultar Saldo e Dados\n";
        cout << "6. Aplicar Juros (Conta Poupanca)\n";
        cout << "7. Exibir Historico de Transacoes\n";
        cout << "8. Listar Todas as Contas\n";
        cout << "0. Sair\n";
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {
            cout << "Entrada invalida. Digite um numero.\n";
            limparEntrada();
            continue;
        }
        limparEntrada();

        switch (opcao) {
            case 1: {
                string numero, titular;
                double saldoInicial, limite;
                cout << "Numero da conta: ";
                getline(cin, numero);
                if (buscarConta(contas, numero) != nullptr) {
                    cout << "Ja existe uma conta com esse numero.\n";
                    break;
                }
                cout << "Nome do titular: ";
                getline(cin, titular);
                cout << "Saldo inicial: R$ ";
                cin >> saldoInicial;
                cout << "Limite do cheque especial: R$ ";
                cin >> limite;
                limparEntrada();

                contas.push_back(new ContaCorrente(numero, titular, saldoInicial, limite));
                cout << "Conta Corrente cadastrada com sucesso!\n";
                break;
            }
            case 2: {
                string numero, titular;
                double saldoInicial, taxaPercentual;
                cout << "Numero da conta: ";
                getline(cin, numero);
                if (buscarConta(contas, numero) != nullptr) {
                    cout << "Ja existe uma conta com esse numero.\n";
                    break;
                }
                cout << "Nome do titular: ";
                getline(cin, titular);
                cout << "Saldo inicial: R$ ";
                cin >> saldoInicial;
                cout << "Taxa de juros (% ao periodo, ex: 2.5): ";
                cin >> taxaPercentual;
                limparEntrada();

                contas.push_back(new ContaPoupanca(numero, titular, saldoInicial, taxaPercentual / 100.0));
                cout << "Conta Poupanca cadastrada com sucesso!\n";
                break;
            }
            case 3: {
                string numero;
                double valor;
                cout << "Numero da conta: ";
                getline(cin, numero);
                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }
                cout << "Valor do deposito: R$ ";
                cin >> valor;
                limparEntrada();
                conta->depositar(valor);
                break;
            }
            case 4: {
                string numero;
                double valor;
                cout << "Numero da conta: ";
                getline(cin, numero);
                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }
                cout << "Valor do saque: R$ ";
                cin >> valor;
                limparEntrada();
                conta->sacar(valor);
                break;
            }
            case 5: {
                string numero;
                cout << "Numero da conta: ";
                getline(cin, numero);
                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }
                conta->exibirDados();
                cout << "Saldo atual: R$ " << conta->consultarSaldo() << "\n";
                break;
            }
            case 6: {
                string numero;
                cout << "Numero da conta poupanca: ";
                getline(cin, numero);
                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }
                ContaPoupanca* poupanca = dynamic_cast<ContaPoupanca*>(conta);
                if (!poupanca) {
                    cout << "Erro: A aplicacao de juros so e permitida em Conta Poupanca.\n";
                    break;
                }
                poupanca->aplicarJuros();
                break;
            }
            case 7: {
                string numero;
                cout << "Numero da conta: ";
                getline(cin, numero);
                Conta* conta = buscarConta(contas, numero);
                if (!conta) {
                    cout << "Conta nao encontrada.\n";
                    break;
                }
                conta->exibirHistorico();
                break;
            }
            case 8: {
                if (contas.empty()) {
                    cout << "Nenhuma conta cadastrada.\n";
                } else {
                    cout << "\n--- Contas Cadastradas ---\n";
                    for (size_t i = 0; i < contas.size(); ++i) {
                        contas[i]->exibirDados();
                    }
                }
                break;
            }
            case 0:
                cout << "A encerrar o sistema...\n";
                break;
            default:
                cout << "Opcao invalida.\n";
                break;
        }
    } while (opcao != 0);

    for (size_t i = 0; i < contas.size(); ++i) {
        delete contas[i];
    }
    contas.clear();

    return 0;
}
