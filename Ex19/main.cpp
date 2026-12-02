#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct ResultadoBusca {
    int ocorrencias;
    std::vector<size_t> indices;
};

ResultadoBusca buscarValor(const std::vector<double>& numeros, double alvo) {
    if (numeros.empty()) {
        throw std::invalid_argument("Nao e possivel buscar em um vetor vazio.");
    }

    ResultadoBusca res{0, {}};
    for (size_t i = 0; i < numeros.size(); ++i) {
        if (numeros[i] == alvo) {
            res.ocorrencias += 1;
            res.indices.push_back(i);
        }
    }
    return res;
}

void executarInterativo() {
    int quantidade = 0;
    std::cout << "Quantos numeros deseja cadastrar? ";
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
            std::cout << "Entrada invalida.\n";
            return;
        }
        numeros.push_back(valor);
    }

    double alvo = 0.0;
    std::cout << "Digite o numero que deseja buscar: ";
    if (!(std::cin >> alvo)) {
        std::cout << "Alvo invalido.\n";
        return;
    }

    try {
        ResultadoBusca res = buscarValor(numeros, alvo);
        std::cout << "Ocorrencias encontradas: " << res.ocorrencias << "\n";
        if (!res.indices.empty()) {
            std::cout << "Indices: ";
            for (size_t idx : res.indices) {
                std::cout << idx << " ";
            }
            std::cout << "\n";
        }
    } catch (const std::exception& e) {
        std::cout << "Erro: " << e.what() << "\n";
    }
}

void rodarTestes() {
    std::cout << "--- Testes Exercicio 19 (Busca e Ocorrencias - C++) ---\n";

    ResultadoBusca t1 = buscarValor({5.0, 2.0, 5.0, 9.0, 5.0}, 5.0);
    std::cout << "[Valida] buscar 5.0 -> ocorrencias=" << t1.ocorrencias << "\n";

    ResultadoBusca t2 = buscarValor({1.0, 2.0, 3.0}, 99.0);
    std::cout << "[Fronteira ausente] buscar 99.0 -> ocorrencias=" << t2.ocorrencias << "\n";

    try {
        buscarValor({}, 1.0);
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