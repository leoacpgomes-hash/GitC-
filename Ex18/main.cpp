#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct ResultadoPares {
    std::vector<int> pares;
    int somaPares;
};

ResultadoPares processarPares(const std::vector<int>& numeros) {
    if (numeros.empty()) {
        throw std::invalid_argument("A lista de numeros nao pode estar vazia.");
    }

    ResultadoPares resultado{{}, 0};
    for (int n : numeros) {
        if (n % 2 == 0) {
            resultado.pares.push_back(n);
            resultado.somaPares += n;
        }
    }
    return resultado;
}

void executarInterativo() {
    int quantidade = 0;
    std::cout << "Quantos numeros inteiros deseja digitar? ";
    if (!(std::cin >> quantidade) || quantidade <= 0) {
        std::cout << "Quantidade invalida.\n";
        return;
    }

    std::vector<int> numeros;
    numeros.reserve(static_cast<size_t>(quantidade));

    for (int i = 0; i < quantidade; ++i) {
        int valor = 0;
        std::cout << "Digite o " << (i + 1) << "o inteiro: ";
        if (!(std::cin >> valor)) {
            std::cout << "Entrada invalida: digite um numero inteiro.\n";
            return;
        }
        numeros.push_back(valor);
    }

    try {
        ResultadoPares res = processarPares(numeros);
        std::cout << "Quantidade de pares: " << res.pares.size()
                  << " | Soma dos pares: " << res.somaPares << "\n";
    } catch (const std::exception& e) {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

void rodarTestes() {
    std::cout << "--- Testes Exercicio 18 (Pares e Soma - C++) ---\n";

    ResultadoPares t1 = processarPares({1, 2, 3, 4, 5, 6});
    std::cout << "[Valida] {1..6} -> qtd pares=" << t1.pares.size()
              << ", soma=" << t1.somaPares << "\n";

    ResultadoPares t2 = processarPares({1, 3, 5});
    std::cout << "[Fronteira sem pares] {1, 3, 5} -> qtd pares=" << t2.pares.size()
              << ", soma=" << t2.somaPares << "\n";

    try {
        processarPares({});
    } catch (const std::exception& e) {
        std::cout << "[Invalida vetor vazio] Erro tratado -> " << e.what() << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        rodarTestes();
        return 0;
    }
    executarInterativo();
    return 0;
}