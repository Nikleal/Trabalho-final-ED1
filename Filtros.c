#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Imagem.h"
#include "Filtros.h"

/**
 * @brief Converte uma imagem para escala de cinza
 * 
 * @param img Ponteiro para a imagem a ser convertida
 */
void escalaDeCinzaImagem(Imagem *img){
    int largura = obtemLargura(img);
    int altura = obtemAltura(img);

    //percorre cada pixel da imagem obtendo seu valor original
    for (int i = 0; i < altura; i++){
        for (int j = 0; j < largura; j++){
            Cor pixel = obtemCorPixel(img, i, j);
            //calcula a media para obter o tom cinza
            int cinza = (pixel.r + pixel.g + pixel.b) / 3;
            
            Cor novaCor = {cinza, cinza, cinza};
            recolorePixel(img, i, j, novaCor);
        }
    }    
}

int transformaValor(int valor){
    if (valor < 0){
        return -valor; 
    } else{
        return valor;
    }
}

/**
 * @brief Aplica o filtro Sobel a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void filtroSobel(Imagem *img){
    
    Imagem *copia = copiaImagem(img);
    if (copia == NULL) return;

    int largura = obtemLargura(img);
    int altura = obtemAltura(img);
    //percorre a imagem de 1 até -1 para não acessar pixels fora da imagem
    for (int y = 1; y < altura - 1; y++){
        for (int x = 1; x < largura - 1; x++){
            
            Cor px1 = obtemCorPixel(copia, y+1, x-1); 
            Cor px2 = obtemCorPixel(copia, y+1, x);   
            Cor px3 = obtemCorPixel(copia, y+1, x+1);

            Cor px4 = obtemCorPixel(copia, y, x-1);   
            Cor px6 = obtemCorPixel(copia, y, x+1);  

            Cor px7 = obtemCorPixel(copia, y-1, x-1); 
            Cor px8 = obtemCorPixel(copia, y-1, x);  
            Cor px9 = obtemCorPixel(copia, y-1, x+1); 
            
            //calcula o gradiente horizontal aplicando a matriz passada
            int valorRx = (px7.r + 2*px4.r + px1.r) - (px9.r + 2*px6.r + px3.r);
            int valorGx = (px7.g + 2*px4.g + px1.g) - (px9.g + 2*px6.g + px3.g);
            int valorBx = (px7.b + 2*px4.b + px1.b) - (px9.b + 2*px6.b + px3.b);

            //calcula o gradiente vertical aplicando a matriz passada
            int valorRy = (px7.r + 2*px8.r + px9.r) - (px1.r + 2*px2.r + px3.r);
            int valorGy = (px7.g + 2*px8.g + px9.g) - (px1.g + 2*px2.g + px3.g);
            int valorBy = (px7.b + 2*px8.b + px9.b) - (px1.b + 2*px2.b + px3.b);
          
            //transforma os valores para positivo
            int finalRx = transformaValor(valorRx);
            int finalRy = transformaValor(valorRy);
            int resultadoR = (finalRx + finalRy) / 2;

            int finalGx = transformaValor(valorGx);
            int finalGy = transformaValor(valorGy);
            int resultadoG = (finalGx + finalGy) / 2;

            int finalBx = transformaValor(valorBx);
            int finalBy = transformaValor(valorBy);
            int resultadoB = (finalBx + finalBy) / 2;

            //mantém os vslores entre 0 e 255
            Cor novaCor;
            novaCor.r = ajustaCor(resultadoR);
            novaCor.g = ajustaCor(resultadoG);
            novaCor.b = ajustaCor(resultadoB);

            recolorePixel(img, y, x, novaCor);
        }
    }
    liberaImagem(copia);
}

/**
 * @brief Aplica o filtro Laplace a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void deteccaoBordasLaplace(Imagem *img) {

    Imagem *copia = copiaImagem(img);
    if (copia == NULL) return;

    int largura = obtemLargura(img);
    int altura = obtemAltura(img);

    //percorre do segundo até o penultimo pixel
    for (int y = 1; y < altura - 1; y++){
        for (int x = 1; x < largura - 1; x++){
            
            //obetem a cor do pixel do meio e dos seus vizinhos
            Cor pxCentro = obtemCorPixel(copia, y, x);
            Cor pxCima   = obtemCorPixel(copia, y - 1, x);
            Cor pxBaixo  = obtemCorPixel(copia, y + 1, x);
            Cor pxEsquerda = obtemCorPixel(copia, y, x - 1);
            Cor pxDireita  = obtemCorPixel(copia, y, x + 1);

            //apliquei o calculo para a matriz de laplace
            int novoR = (4 * pxCentro.r) - pxCima.r - pxBaixo.r - pxEsquerda.r - pxDireita.r;
            int novoG = (4 * pxCentro.g) - pxCima.g - pxBaixo.g - pxEsquerda.g - pxDireita.g;
            int novoB = (4 * pxCentro.b) - pxCima.b - pxBaixo.b - pxEsquerda.b - pxDireita.b;

            //mantém os vslores entre 0 e 255
            Cor nova;
            nova.r = ajustaCor(novoR);
            nova.g = ajustaCor(novoG);
            nova.b = ajustaCor(novoB);

            recolorePixel(img, y, x, nova);
        }
    }
    liberaImagem(copia);
}

/**
 * @brief Aplica um filtro personalizado a uma imagem
 * 
 * @param img Ponteiro para a imagem a ser filtrada
 */
void meuFiltro(Imagem *img){

    Imagem *copia = copiaImagem(img);
    if(copia == NULL) return;

    int largura = obtemLargura(img);
    int altura = obtemAltura(img);

    //percorro de modo a evitar as bordas
    for (int y = 1; y < altura - 1; y++){
        for (int x = 1; x < largura - 1; x++){
            
            //obtenho a cor de acordo com a matriz, evitando p3, p5 e p7 pois é multiplo de 0
            Cor px1 = obtemCorPixel(copia, y-1, x-1); 
            Cor px2 = obtemCorPixel(copia, y-1, x);  
            
            Cor px4 = obtemCorPixel(copia, y, x-1);   
            Cor px6 = obtemCorPixel(copia, y, x+1); 
            
            Cor px8 = obtemCorPixel(copia, y+1, x);   
            Cor px9 = obtemCorPixel(copia, y+1, x+1);
            
            //apliquei o calculo para a matriz
            int r = (-2 * px1.r) + (-1 * px2.r) + (-1 * px4.r) + (px6.r) + (px8.r) + (2 * px9.r);
            int g = (-2 * px1.g) + (-1 * px2.g) + (-1 * px4.g) + (px6.g) + (px8.g) + (2 * px9.g);
            int b = (-2 * px1.b) + (-1 * px2.b) + (-1 * px4.b) + (px6.b) + (px8.b) + (2 * px9.b);

            //aplico 128 nas áres sem bordas que gera o cinza médio.
            r = r + 128;
            g = g + 128;
            b = b + 128;

            int cinza = (r + g + b) / 3;

            //mantém os vslores entre 0 e 255
            Cor novaCor;
            novaCor.r = ajustaCor(cinza);
            novaCor.g = ajustaCor(cinza);
            novaCor.b = ajustaCor(cinza);

            recolorePixel(img, y, x, novaCor);
        }
    }
    
    liberaImagem(copia);
}