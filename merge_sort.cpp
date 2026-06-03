#include <iostream>
#include <vector>
#include <random>
#include <chrono> // Medição de tempo de execução
#include <cmath> // Funções matemáticas
#include <numeric> // Função accumulate para somar elementos do vetor
#include <iomanip> // Formatação de saída
#include <fstream> // Leitura e escrita de arquivos
#include <algorithm> // Função min_element e max_element
using namespace std;

vector<uint16_t> vector_generator(size_t size){
    // Criando um vetor
    vector<uint16_t> v(size);

    // Gerador
    random_device rd;
    mt19937 gen(rd());

    // Valores possíveis para os elementos do vetor
    uniform_int_distribution<> dist(0, 65535);

    for (size_t i = 0; i < size; i++) {
        v[i] = dist(gen);
    }
    return v;
}

void merge(vector<uint16_t>& arr, int left, int mid, int right){
    int n1 = mid - left +1;
    int n2 = right - mid;

    // Criando vetores temporários
    vector<uint16_t> L(n1), R(n2);

    // Copiando os dados para vetor L e R
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    // Juntando os vetores temporários
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;  
      }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copiando elementos restantes de L[]
    while (i < n1) {
        arr[k++] = L[i++];
    }

    // Copiando elementos restantes de R{}
    while (j < n2) {
        arr[k++] = R[j++];
    }
}

// função principal recursiva
void mergeSort(vector<uint16_t>& arr, int left, int right){
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Funções para calcular o tempo de execução
double media(const vector<double>& v) {
    return accumulate(v.begin(), v.end(), 0.0) / v.size();
}


double desvio_padrao(const vector<double>& v, double med) {
    double soma = 0.0;
    for (double x : v){
        soma += (x - med) * (x - med);
    }
    return sqrt(soma / v.size());
}

int main() {

    const int QUANT_VETORES = 50;
    const vector<size_t> TAMANHOS = {10000, 100000, 1000000, 10000000, 100000000};

    // Arquivo CSV para armazenar os resultados
    ofstream csv("merge_sort_resultados.csv");
    csv << "tamanho,media_ms,desvio_padrao_ms\n"; // Cabeçalho

    // Loop para percorrer cada tamanho de vetor
    for (size_t tamanho : TAMANHOS) {
 
        cout << "\n  Tamanho: " << tamanho << " elementos\n";
        cout << "  ----------------------------------------\n";
 
        vector<double> tempos;
        tempos.reserve(QUANT_VETORES); // permite que não se acomule o tempo de um tamanho com o próximo

    // 50 vetores para cada tamanho
    for (int i = 0; i < QUANT_VETORES; i++){
        vector<uint16_t> v = vector_generator(tamanho);

        cout << " Vetor " << setw(2) << (i+1)  << ": ";
        cout.flush(); // Garante que a mensagem seja exibida antes de iniciar a ordenação

        auto inicio = chrono::high_resolution_clock::now();
        mergeSort(v, 0, v.size() - 1);
        auto fim = chrono::high_resolution_clock::now();

        double ms = chrono::duration<double, milli>(fim - inicio).count();
        tempos.push_back(ms);

        cout << fixed << setprecision(2) << ms << "ms\n";
    }

    // Calculando média e desvio padrão
    double med = media(tempos);
    double dp = desvio_padrao(tempos, med);
    double min_tempo = *min_element(tempos.begin(), tempos.end());
    double max_tempo = *max_element(tempos.begin(), tempos.end());

    cout << fixed << setprecision(4);
    cout << "Tempo mínimo: " << min_tempo << "ms\n"; // * retorna um iterador para o elemento
    cout << "Tempo máximo: " << max_tempo << "ms\n";
    cout << "Média: " << med << "ms\n";
    cout << "Desvio padrão: " << dp << "ms\n";

    // Escreve os resultados no arquivo CSV
    csv << tamanho << "," << fixed << setprecision(4) << med << "," << dp << "\n";
    }

    csv.close();

    cout << "\nResultados salvos em 'merge_sort_resultados.csv'\n";

    return 0;
}

// Aluno: Arthur Marshall Cavalcante Rezende
// Matrícula: 2415310048