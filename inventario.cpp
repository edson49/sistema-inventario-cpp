#include <iostream>
#include <vector>    // Para a lista de produtos (inventario)
#include <list>      // Para o historico de vendas
#include <set>       // Para as categorias unicas
#include <map>       // Para contagens e valores por categoria
#include <string>
#include <algorithm> // Para std::find_if
#include <iomanip>   // Para formatacao de saida

using namespace std;

// --- 1. Classe Produto ---
class Produto {
public:
    string nome;
    string categoria; // Adicionando categoria para os maps e set
    double preco;
    int estoque;

    // Construtor
    Produto(string n, string cat, double p, int e)
        : nome(n), categoria(cat), preco(p), estoque(e) {}

    // Sobrecarga do operador << para facilitar a impressao
    friend ostream& operator<<(ostream& os, const Produto& p) {
        os << "[" << p.nome << "] - Cat: " << p.categoria
           << " | Preco: R$" << fixed << setprecision(2) << p.preco
           << " | Estoque: " << p.estoque << " unidades.";
        return os;
    }
};

// --- 2. Classe Inventario ---
class Inventario {
private:
    // **STL Containers**
    vector<Produto> produtos;                       // Lista principal de produtos
    set<string> categorias_unicas;                  // Categorias únicas
    map<string, int> contagem_por_categoria;        // Contagem de produtos por categoria
    map<string, double> valor_total_por_categoria;  // Valor total em estoque por categoria
    list<Produto> historico_vendas;                 // Histórico de produtos vendidos

    // Função auxiliar para atualizar as estruturas map e set
    void atualizar_contadores(const Produto& p, int fator) {
        // Atualiza o set de categorias (o set garante a unicidade automaticamente)
        categorias_unicas.insert(p.categoria);

        // Atualiza a contagem total de itens em estoque (o map lida com a criação/atualização)
        contagem_por_categoria[p.categoria] += p.estoque * fator;

        // Atualiza o valor total em estoque
        valor_total_por_categoria[p.categoria] += (p.preco * p.estoque) * fator;
    }

public:
    // --- Funções Requeridas ---

    /**
     * @brief Adiciona um novo produto ao inventário ou atualiza um existente.
     */
    void adicionar_produto(const string& nome, const string& categoria, double preco, int estoque) {
        // Tenta encontrar um produto com o mesmo nome
        auto it = find_if(produtos.begin(), produtos.end(),
                          [&](const Produto& p) { return p.nome == nome; });

        if (it != produtos.end()) {
            // Produto existente: remove o impacto antigo antes de atualizar
            atualizar_contadores(*it, -1); 

            // Atualiza o produto existente
            it->categoria = categoria; // Pode ter mudado
            it->preco = preco;         // Pode ter mudado
            it->estoque += estoque;    // Adiciona ao estoque existente
            cout << "-> Produto " << nome << " atualizado. Novo estoque: " << it->estoque << endl;

            // Adiciona o novo impacto
            atualizar_contadores(*it, 1);
        } else {
            // Novo produto
            Produto novo_produto(nome, categoria, preco, estoque);
            produtos.push_back(novo_produto); // Adiciona ao vector
            cout << "-> Produto " << nome << " adicionado com sucesso." << endl;
            
            // Atualiza contadores
            atualizar_contadores(novo_produto, 1);
        }
    }

    /**
     * @brief Busca e retorna um ponteiro para um produto pelo nome.
     */
    Produto* buscar_produto(const string& nome) {
        // Uso de find_if (melhor que loop manual)
        auto it = find_if(produtos.begin(), produtos.end(),
                          [&](const Produto& p) { return p.nome == nome; });

        return (it != produtos.end()) ? &(*it) : nullptr;
    }

    /**
     * @brief Lista todos os produtos de uma categoria específica.
     */
    void listar_por_categoria(const string& categoria) const {
        cout << "\n--- Produtos na Categoria: " << categoria << " ---" << endl;
        bool encontrado = false;
        // Uso de range-based for
        for (const auto& p : produtos) {
            if (p.categoria == categoria) {
                cout << p << endl;
                encontrado = true;
            }
        }
        if (!encontrado) {
            cout << "Nenhum produto encontrado nesta categoria." << endl;
        }
    }

    /**
     * @brief Calcula e retorna o valor total de todos os produtos em estoque.
     */
    double calcular_valor_total_inventario() const {
        double total = 0.0;
        // Uso do map para calcular o total de forma eficiente
        // Note: O cálculo é mais eficiente usando o map pré-calculado
        for (const auto& pair : valor_total_por_categoria) {
            total += pair.second;
        }
        return total;
    }

    /**
     * @brief Registra uma venda, removendo do estoque e adicionando ao histórico.
     */
    bool registrar_venda(const string& nome, int quantidade) {
        Produto* p = buscar_produto(nome);
        if (!p) {
            cout << "Venda falhou: Produto " << nome << " nao encontrado." << endl;
            return false;
        }

        if (p->estoque < quantidade) {
            cout << "Venda falhou: Estoque insuficiente. Apenas " << p->estoque << " unidades disponiveis." << endl;
            return false;
        }

        // 1. Atualiza contadores (diminui o impacto do estoque antigo)
        atualizar_contadores(*p, -1);

        // 2. Registra a venda no histórico (copia o produto antes de mudar o estoque)
        Produto item_vendido = *p; // Cria uma copia
        item_vendido.estoque = quantidade; // Apenas a quantidade vendida

        // Adiciona à list (list é ideal para inserção rápida no início/fim, como histórico)
        historico_vendas.push_back(item_vendido); 

        // 3. Remove do estoque atual
        p->estoque -= quantidade;

        // 4. Atualiza contadores (adiciona o impacto do novo estoque reduzido)
        // Se o estoque for 0, o impacto nos contadores será 0.
        atualizar_contadores(*p, 1); 

        cout << "Venda de " << quantidade << "x " << nome << " registrada com sucesso!" << endl;
        return true;
    }

    // --- Funções de Relatório (para demonstração) ---

    void imprimir_inventario_completo() const {
        cout << "\n=======================================" << endl;
        cout << "         INVENTARIO COMPLETO             " << endl;
        cout << "=======================================" << endl;
        // Uso de range-based for
        for (const auto& p : produtos) {
            cout << p << endl;
        }
        cout << "---------------------------------------" << endl;
    }

    void imprimir_contadores() const {
        cout << "\n=======================================" << endl;
        cout << "         ESTRUTURAS AUXILIARES           " << endl;
        cout << "=======================================" << endl;
        
        // set: Categorias Únicas
        cout << "### Categorias Unicas (SET):" << endl;
        for (const auto& cat : categorias_unicas) { // set é ordenado por padrão
            cout << "- " << cat << endl;
        }
        
        // map: Contagem de Produtos por Categoria
        cout << "\n### Contagem de Itens em Estoque por Categoria (MAP<string, int>):" << endl;
        for (const auto& pair : contagem_por_categoria) { // map é ordenado por chave
            cout << "- " << pair.first << ": " << pair.second << " unidades" << endl;
        }
        
        // map: Valor Total em Estoque por Categoria
        cout << "\n### Valor Total em Estoque por Categoria (MAP<string, double>):" << endl;
        for (const auto& pair : valor_total_por_categoria) { // map é ordenado por chave
            cout << "- " << pair.first << ": R$" << fixed << setprecision(2) << pair.second << endl;
        }
        cout << "---------------------------------------" << endl;
    }
    
    void imprimir_historico_vendas() const {
        cout << "\n=======================================" << endl;
        cout << "        HISTORICO DE VENDAS (LIST)       " << endl;
        cout << "=======================================" << endl;
        // list: Histórico de Vendas
        if (historico_vendas.empty()) {
            cout << "Nenhuma venda registrada ainda." << endl;
            return;
        }
        // Itera sobre a list, usando auto& para evitar cópias desnecessárias
        for (const auto& venda : historico_vendas) { 
            cout << "- " << venda.nome << " (" << venda.estoque << "x) @ R$" 
                 << fixed << setprecision(2) << venda.preco << " (Total: R$" 
                 << fixed << setprecision(2) << venda.preco * venda.estoque << ")" << endl;
        }
        cout << "---------------------------------------" << endl;
    }
};


// --- 3. Função Principal (Exemplo de Uso) ---
int main() {
    Inventario loja;

    cout << "### 1. Adicionar Produtos ###" << endl;
    loja.adicionar_produto("Monitor 27p", "Eletronicos", 1500.00, 10);
    loja.adicionar_produto("Teclado Mecanico", "Eletronicos", 350.00, 25);
    loja.adicionar_produto("Mouse Sem Fio", "Eletronicos", 150.00, 50);
    loja.adicionar_produto("Caneca Geek", "Decoracao", 45.00, 100);
    loja.adicionar_produto("Poster Star", "Decoracao", 30.00, 70);
    // Adiciona ao estoque de um produto existente (testa a atualização)
    loja.adicionar_produto("Monitor 27p", "Eletronicos", 1500.00, 5);
    
    loja.imprimir_contadores();
    loja.imprimir_inventario_completo();
    
    // --- Testes de Funcionalidade ---
    
    cout << "\n### 2. Buscar Produto ###" << endl;
    Produto* monitor = loja.buscar_produto("Monitor 27p");
    if (monitor) {
        cout << "Busca: Produto encontrado: " << *monitor << endl;
    } else {
        cout << "Busca: Produto nao encontrado." << endl;
    }
    
    cout << "\n### 3. Listar por Categoria ###" << endl;
    loja.listar_por_categoria("Eletronicos");
    loja.listar_por_categoria("Moveis"); // Testa categoria vazia
    
    cout << "\n### 4. Calcular Valor Total do Inventario ###" << endl;
    double valor_total = loja.calcular_valor_total_inventario();
    cout << "Valor Total Estimado do Inventario: R$" << fixed << setprecision(2) << valor_total << endl;
    
    cout << "\n### 5. Registrar Vendas ###" << endl;
    loja.registrar_venda("Monitor 27p", 2);  // Estoque era 15, vai para 13
    loja.registrar_venda("Caneca Geek", 50); // Estoque era 100, vai para 50
    loja.registrar_venda("Monitor 27p", 20); // Venda falha (apenas 13 em estoque)

    loja.imprimir_historico_vendas();
    loja.imprimir_inventario_completo();
    
    // Mostra os contadores após as vendas
    loja.imprimir_contadores();

    return 0;
}