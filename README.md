# FotoXop 🎨🖼️

O **FotoXop** é um editor de imagens robusto desenvolvido em linguagem **C**, utilizando a biblioteca **GTK3** para a interface gráfica. Este projeto foi desenvolvido como trabalho final da disciplina de Estruturas de Dados I na Universidade Federal do Espírito Santo (UFES) - Campus São Mateus.

O grande diferencial deste software é que toda a lógica de manipulação de dados — desde o sistema de "Desfazer" até a busca otimizada de cores — foi implementada manualmente, sem o uso de bibliotecas prontas para estruturas de dados.

## 🚀 Funcionalidades e Estruturas de Dados

A arquitetura do projeto integra conceitos clássicos de ciência da computação para garantir eficiência no processamento:

* **Matrizes Dinâmicas (`Imagem.c`):** Gerenciamento de pixels (RGB) em memória para imagens nos formatos PPM/PNM.
* **Sistema de Desfazer (`Pilha.c`):** Utiliza uma **Pilha (Stack)** dinâmica para armazenar os estados anteriores da imagem. Cada vez que um filtro é aplicado, o estado anterior é "empilhado", permitindo a reversão total das edições.
* **Substituição de Cores com Tolerância (`AVL.c`, `Lista.c` & `Cor.c`):** - Ao clicar em um pixel, o sistema utiliza uma **Árvore AVL** (Árvore Binária de Busca Balanceada) para indexar as cores da imagem.
    - A busca por cores similares utiliza a **Distância Euclidiana** no espaço RGB.
    - As coordenadas dos pixels afetados são armazenadas em uma **Lista Encadeada** para garantir que a recoloração seja precisa e eficiente.
* **Filtros de Imagem:**
    - Escala de Cinza, Brilho e Contraste.
    - Filtros de detecção de bordas (Laplace e Sobel).
    - Interface estilizada via CSS (`estilo.css`) para um visual moderno.

## 🛠️ Tecnologias

![C](https://img.shields.io/badge/c-%2300599C.svg?style=for-the-badge&logo=c&logoColor=white)
![GTK3](https://img.shields.io/badge/GTK3-7FE719?style=for-the-badge&logo=gtk&logoColor=333333)
![Ubuntu](https://img.shields.io/badge/Ubuntu-E95420?style=for-the-badge&logo=ubuntu&logoColor=white)

## ⚙️ Como compilar e executar (Linux/Ubuntu)

Certifique-se de ter as dependências do GTK3 instaladas no seu sistema.

**1. Instalação das dependências:**
```bash
sudo apt update
sudo apt install libgtk-3-dev
