Projeto EAN-8 em Linguagem C

Sobre o projeto

Este projeto foi desenvolvido em linguagem C e tem como objetivo realizar a geração e a extração de códigos de barras no padrão EAN-8, utilizando imagens no formato PBM (Portable Bitmap).

O sistema é dividido em dois programas: um responsável por gerar a imagem do código de barras e outro responsável por realizar sua leitura e recuperar o identificador original.

FUNCIONALIDADES:

Validação de identificadores EAN-8;

Cálculo do dígito verificador;

Codificação dos oito dígitos no padrão EAN-8;

Geração de imagens de códigos de barras no formato PBM;

Leitura e interpretação de arquivos PBM;

Localização e extração de códigos de barras;

Verificação de arquivos inválidos ou inexistentes;

Proteção contra sobrescrita de arquivos existentes.

ORGANIZAÇÃO DE ARQUIVOS 

Arquivo e sua descrição

ean8.h

Declarações e estruturas do projeto.

ean8.c

Funções de validação, codificação e manipulação de imagens.

gerar.c

Programa responsável pela geração do código de barras.

extrair.c

Programa responsável pela leitura e extração do código.


TECNOLOGIAS UTILIZADAS:

Linguagem C

GCC (compilador)

Visual Studio Code

Formato de imagem PBM (P1)


COMPILAÇÃO

Para compilar os programas utilizando o GCC:

gcc gerar.c ean8.c -o gerar.exe

gcc extrair.c ean8.c -o extrair.exe


EXECUÇÃO

Gerar código de barras

./gerar.exe 40170725


O programa também permite informar parâmetros opcionais:

gerar.exe IDENTIFICADOR [MARGEM] [LARGURA_AREA] [ALTURA] [ARQUIVO.pbm]

Extrair código de barras

./extrair.exe codigo.pbm

O programa realizará a leitura da imagem e tentará recuperar o identificador EAN-8.

Testes realizados

Foram realizados testes para verificar:

Identificadores inválidos.

Arquivos PBM inexistentes.

Arquivos PBM válidos sem código de barras.

Proteção contra sobrescrita de arquivos existentes.

Geração e extração de identificadores EAN-8 válidos.


Objetivo acadêmico

Projeto desenvolvido como atividade acadêmica da disciplina de Introdução à Programação, com o propósito de aplicar conceitos de programação em C, manipulação de arquivos, alocação dinâmica de memória, validação de dados e organização de programas em múltiplos arquivos.
