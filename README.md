# FotoXop 🎨🖼️

Um editor de imagens completo desenvolvido inteiramente na linguagem **C**, com interface gráfica moderna construída utilizando **GTK3**. 

Este projeto foi o trabalho final da disciplina de Estruturas de Dados I (UFES) e tem como objetivo principal aplicar estruturas de dados clássicas (Pilhas, Listas e Árvores) na resolução de problemas reais de processamento de imagens.

## 🚀 Funcionalidades e Estruturas de Dados

O diferencial deste projeto é que as ferramentas de edição não utilizam bibliotecas prontas do C para a lógica de dados; tudo foi implementado do zero:

* **Matrizes Dinâmicas (`Imagem.c`):** Leitura, alocação e manipulação de pixels (RGB) de imagens nos formatos PPM/PNM.
* **Sistema de Desfazer - *Ctrl+Z* (`Pilha.c`):** Implementação de uma **Pilha (Stack)** dinâmica para armazenar os estados anteriores da imagem, permitindo reverter filtros aplicados.
* **Substituição Inteligente de Cores (`AVL.c` e `Lista.c`):** Ferramenta acionada com o botão direito para trocar cores com base em *tolerância*. Utiliza uma **Árvore AVL** para indexar todas as cores da imagem em tempo de execução, otimizando a busca por cores exatas ou aproximadas, retornando uma **Lista Encadeada** com as coordenadas (x, y) dos pixels a serem alterados.
* **Filtros de Processamento de Imagem:**
  - Escala de Cinza
  - Brilho e Contraste
  - Detecção de Bordas (Filtro de Laplace)
  - Filtro de Sobel
  - Filtro Customizado

## 🛠️ Tecnologias Utilizadas

![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
![GTK3](https://img.shields.io/badge/GTK3-7FE719?style=for-the-badge&logo=gtk&logoColor=333333)
![Ubuntu](https://img.shields.io/badge/Ubuntu-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)

## ⚙️ Como compilar e executar (Linux/Ubuntu)

Como o projeto possui uma interface gráfica, é necessário ter a biblioteca do GTK3 instalada no seu sistema.

**1. Instale as dependências do GTK3:**
```bash
sudo apt update
sudo apt install libgtk-3-dev
