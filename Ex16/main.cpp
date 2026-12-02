#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

double calcularMedia(const std::vector<double>& valores) {
    if (valores.empty()) {
        throw std::invalid_argument("O vetor de números não pode estar vazio.");
    }

    double soma = 0.0;
    for (double v : valores) {
        soma += v;
    }
    return soma / static_cast<double>(valores.size());
}

void executarTestes() {
    std::cout << "=== Testes Exercício 16 (Vetor e Média - C++) ===\n";

    std::cout << "[Válida] Média de {8.0, 9.0, 10.0} = "
              << calcularMedia({8.0, 9.0, 10.0}) << "\n";

    std::cout << "[Fronteira 1 elemento] Média de {-5.0} = "
              << calcularMedia({-5.0}) << "\n";

    try {
        calcularMedia({});
        std::cout << "[Inválida vetor vazio] Falhou: deveria lançar exceção.\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "[Inválida vetor vazio] Erro tratado -> " << e.what() << "\n";
    }
}

void executarInterativo() {
    int quantidade = 0;
    std::cout << "Quantos números deseja informar? ";
    if (!(std::cin >> quantidade) || quantidade <= 0) {
        std::cout << "Entrada inválida: informe uma quantidade inteira maior que zero.\n";
        return;
    }

    std::vector<double> numeros;
    numeros.reserve(static_cast<size_t>(quantidade));

    for (int i = 0; i < quantidade; ++i) {
        double valor = 0.0;
        std::cout << "Digite o " << (i + 1) << "º número: ";
        if (!(std::cin >> valor)) {
            std::cout << "Entrada inválida: digite um número válido.\n";
            return;
        }
        numeros.push_back(valor);
    }

    try {
        double media = calcularMedia(numeros);
        std::cout << "Média calculada: " << media << "\n";
    } catch (const std::exception& e) {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        executarTestes();
    } else {
        executarInterativo();
    }
    return 0;
}