#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct ResumoNumeros {
    double menor;
    double maior;
    double amplitude;
};

ResumoNumeros analisarVetor(const std::vector<double>& numeros) {
    if (numeros.empty()) {
        throw std::invalid_argument("O vetor de numeros nao pode estar vazio.");
    }

    auto [minIt, maxIt] = std::minmax_element(numeros.begin(), numeros.end());
    double menor = *minIt;
    double maior = *maxIt;
    return {menor, maior, maior - menor};
}

void executarInterativo() {
    int quantidade = 0;
    std::cout << "Quantos numeros deseja informar? ";
    if (!(std::cin >> quantidade) || quantidade <= 0) {
        std::cout << "Quantidade invalida.\n";
        return;
    }

    std::vector<double> numeros;
    numeros.reserve(static_cast<size_t>(quantidade));

    for (int i = 0; i < quantidade; ++i) {
        double valor = 0.0;
        std::cout << "Digite o " << (i + 1) << "o numero: ";
        if (!(std::cin >> valor)) {
            std::cout << "Entrada invalida: digite um numero valido.\n";
            return;
        }
        numeros.push_back(valor);
    }

    try {
        ResumoNumeros res = analisarVetor(numeros);
        std::cout << "Menor: " << res.menor
                  << " | Maior: " << res.maior
                  << " | Amplitude: " << res.amplitude << "\n";
    } catch (const std::exception& e) {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

void rodarTestes() {
    std::cout << "--- Testes Exercicio 17 (Menor, Maior e Amplitude - C++) ---\n";

    ResumoNumeros t1 = analisarVetor({10.0, 4.0, 25.0, 7.0});
    std::cout << "[Valida] {10, 4, 25, 7} -> menor=" << t1.menor
              << ", maior=" << t1.maior << ", amplitude=" << t1.amplitude << "\n";

    ResumoNumeros t2 = analisarVetor({-3.0});
    std::cout << "[Fronteira 1 elemento] {-3} -> menor=" << t2.menor
              << ", maior=" << t2.maior << ", amplitude=" << t2.amplitude << "\n";

    try {
        analisarVetor({});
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