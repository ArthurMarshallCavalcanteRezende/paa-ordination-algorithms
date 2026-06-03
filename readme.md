# TP1 - Projeto e Ánalise de Algoritimos 

## O material usado como base para a codificação dos algoritimos são:
- Slides presentes no classroom de PAA
- https://www.geeksforgeeks.org/
- https://refactoring.guru/

## Compilação e execução dos algoritimos:

### Linux/WSL:
    1. cd /mnt/caminho para o código desejado
    2. ls (para confirmar que o arquivo está na pasta e seu nome)
    3. g++ nome_arquivo.cpp -o nome_arquivo ("-o nome_arquivo" serve para nomear o executável)
    4. ./nome_aquivo (rodar o executável)

### macOS:
    1. cd /mnt/caminho para o código desejado
    2. g++ --version (para verificar se o compilador está instalado)
    3. g++ nome_arquivo -o nome_arquivo
    4. ./nome_arquivo (rodar o executável)

### Windowns:
    1. cd C:/caminho para o código desejado
    2. g++ --version (para verificar se o compilador está instalado)
    3. g++ nome_arquivo.cpp -o nome_arquivo
    4. nome_arquivo.exe (rodar o executável)


## Arquivos gerados após execução
O código também gera um CSV após execução com dados relacionados a cada tipo de tamanho dos vetores (5 no total)
- merge_sort_resultados.csv
- heap_sort_resultados.csv
- quick_sort_resultados.csv