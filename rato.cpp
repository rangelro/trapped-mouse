#include <iostream> 
#include <string>   
#include <vector>   
#include <stdexcept> 
#include <chrono> 
#include <thread> 

using namespace std;

template <typename T>
class No {
public:
    T dado;
    No* proximo;
    No(T val) : dado(val), proximo(nullptr) {}
};

template <typename T>
class Pilha {
private:
    No<T>* cabeca; 

public:
    Pilha() : cabeca(nullptr) {}

    ~Pilha() {
        while (!estaVazia()) {
            desempilhar();
        }
    }

    void empilhar(T val) {
        No<T>* novoNo = new No<T>(val);
        novoNo->proximo = cabeca;
        cabeca = novoNo;
    }

    void desempilhar() {
        if (estaVazia()) {
            throw runtime_error("Pilha vazia!");
        }
        No<T>* temp = cabeca;
        cabeca = cabeca->proximo;
        delete temp;
    }

    T topo() const {
        if (estaVazia()) {
            throw runtime_error("Pilha vazia!");
        }
        return cabeca->dado;
    }

    bool estaVazia() const {
        return cabeca == nullptr;
    }
};

class Celula {
private:
    int linha; 
    int coluna; 

public:
    Celula(int lin = 0, int col = 0) : linha(lin), coluna(col) {}

    int getLinha() const { return linha; }

    int getColuna() const { return coluna; }

    bool operator==(const Celula& other) const {
        return linha == other.linha && coluna == other.coluna;
    }

    bool operator!=(const Celula& other) const {
        return !(*this == other);
    }
};

class Labirinto; 
ostream& operator<<(ostream& out, const Labirinto& lab);

class Labirinto {
private:
    //variaveis do labirinto
    Celula celulaAtual, celulaSaida, celulaEntrada;
    const char marcadorSaida = 'e';
    const char marcadorEntrada = 'm';
    const char visitado = '.';
    const char passagem = '0';
    const char parede = '1';
    
    Pilha<Celula> pilhaDoLabirinto; 
    vector<string> labirinto;
    int linhas = 0;
    int colunas = 0;

    // Limpa a tela do terminal (multiplataforma)
    void limparTela() {
        // Sequência ANSI para limpar a tela e mover o cursor pro topo
        cout << "\033[2J\033[1;1H";
    }

    void lerLabirinto() {
        cout << "Digite o labirinto (termine com uma linha vazia):" << endl;
        Pilha<string> pilhaLinhas; 
        string linhaStr;

        while (getline(cin, linhaStr) && !linhaStr.empty()) {
            pilhaLinhas.empilhar(parede + linhaStr + parede); 
            if (linhas == 0) {
                colunas = linhaStr.length() + 2; 
            }
            linhas++;
        }
        linhas += 2; 

        labirinto.push_back(string(colunas, parede));

        while (!pilhaLinhas.estaVazia()) {
            labirinto.push_back(pilhaLinhas.topo());
            pilhaLinhas.desempilhar();
        }

        labirinto.push_back(string(colunas, parede));
    }

    void encontrarPosicoesIniciais() {
        for (int i = 0; i < linhas; i++) {
            for (int j = 0; j < colunas; j++) {
                if (labirinto[i][j] == marcadorEntrada) { 
                    celulaEntrada = Celula(i, j);
                    celulaAtual = Celula(i, j); 
                } else if (labirinto[i][j] == marcadorSaida) { 
                    celulaSaida = Celula(i, j);
                }
            }
        }
    }

    void empilharVizinhos(Celula celula) {
        int l = celula.getLinha();
        int c = celula.getColuna();
        
        // Ordem de empilhamento (inversa): Cima, Baixo, Esquerda, Direita
        
        if (labirinto[l-1][c] == passagem || labirinto[l-1][c] == marcadorSaida)
            pilhaDoLabirinto.empilhar(Celula(l - 1, c));

        if (labirinto[l+1][c] == passagem || labirinto[l+1][c] == marcadorSaida)
            pilhaDoLabirinto.empilhar(Celula(l + 1, c));

        if (labirinto[l][c-1] == passagem || labirinto[l][c-1] == marcadorSaida)
            pilhaDoLabirinto.empilhar(Celula(l, c - 1));
        
        if (labirinto[l][c+1] == passagem || labirinto[l][c+1] == marcadorSaida)
            pilhaDoLabirinto.empilhar(Celula(l, c + 1));
    }


public:
    Labirinto() {
        lerLabirinto();
        encontrarPosicoesIniciais();
    }

    // --- FUNCAO DE SAIDA MODIFICADA PARA ANIMACAO ---
    void sairDoLabirinto() {
        if (celulaEntrada == celulaSaida) {
             cout << "\nEntrada e Saida no mesmo lugar!" << endl;
             return;
        }

        // --- Ponto de partida inicial ---
        int lin = celulaAtual.getLinha();
        int col = celulaAtual.getColuna();
        labirinto[lin][col] = 'R'; // Coloca o rato no início

        limparTela();
        cout << "\n--- Ponto de Partida ---" << endl;
        cout << *this;
        this_thread::sleep_for(chrono::milliseconds(10000)); 
        
        labirinto[lin][col] = marcadorEntrada; // Restaura 'm'

        // --- Loop Principal de Busca ---
        while (celulaAtual != celulaSaida) { 
            lin = celulaAtual.getLinha();
            col = celulaAtual.getColuna();
            
            // Marca o caminho como visitado
            if (labirinto[lin][col] != marcadorEntrada) {
                labirinto[lin][col] = visitado; 
            }

            empilharVizinhos(celulaAtual); 

            if (pilhaDoLabirinto.estaVazia()) { 
                limparTela();
                cout << "\nLabirinto SEM SOLUCAO!" << endl; 
                cout << "Estado final (beco sem saida):" << endl;
                labirinto[lin][col] = 'X'; // Mostra onde ficou preso
                cout << *this; 
                return;
            } 
            else {
                // Pega o próximo movimento
                celulaAtual = pilhaDoLabirinto.topo(); 
                pilhaDoLabirinto.desempilhar();
                
                // --- Bloco de Animação ---
                int proxLin = celulaAtual.getLinha();
                int proxCol = celulaAtual.getColuna();
                
                char charOriginal = labirinto[proxLin][proxCol]; 
                
                labirinto[proxLin][proxCol] = 'R'; 

                limparTela();
                cout << "\n--- Procurando Saida ---" << endl;
                cout << *this;
                this_thread::sleep_for(chrono::milliseconds(100));

                // Restaura o caractere original
                labirinto[proxLin][proxCol] = charOriginal;
            }
        }

        // --- Labirinto Resolvido ---
        limparTela();
        labirinto[celulaAtual.getLinha()][celulaAtual.getColuna()] = 'R'; 
        cout << "\nLabirinto RESOLVIDO!" << endl; 
        cout << "Estado final:" << endl;
        cout << *this;
    }

    friend ostream& operator<<(ostream& out, const Labirinto& lab) {
        for (int i = 0; i < lab.linhas; i++) {
            out << lab.labirinto[i] << endl;
        }
        return out;
    }
};

int main() {
    Labirinto meuLabirinto;

    cout << "\n--- Labirinto Inicializado ---" << endl;
    cout << meuLabirinto << endl;
    cout << "Pressione ENTER para iniciar a busca..." << endl;
    cin.get(); // Espera o usuario dar enter

    meuLabirinto.sairDoLabirinto();

    return 0;
}