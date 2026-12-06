# Projeto EAN-8 em Linguagem C

## Sobre o projeto

Este projeto foi desenvolvido em linguagem C com o objetivo de implementar a geração e a extração de códigos de barras no padrão **EAN-8**, utilizando imagens no formato PBM (Portable Bitmap).

O sistema permite validar identificadores, calcular o dígito verificador, codificar informações em barras, gerar imagens e recuperar o identificador a partir de uma imagem existente.

## Funcionalidades

### 1. Geração de código de barras
- Recebe um identificador EAN-8 pela linha de comando.
- Valida se o identificador possui exatamente 8 dígitos numéricos.
- Verifica se o dígito verificador está correto.
- Codifica o identificador em uma sequência de 67 módulos.
- Gera uma imagem de código de barras no formato PBM binário (P4).
- Permite configurar a margem lateral, a largura dos módulos e a altura das barras.
- Utiliza valores padrão quando os parâmetros opcionais não são informados.
- Exibe os oito dígitos abaixo das barras.
- Verifica se o arquivo de saída já existe antes de sobrescrevê-lo.

### 2. Extração de código de barras
- Recebe o nome de um arquivo PBM pela linha de comando.
- Lê imagens nos formatos P1 (texto) e P4 (binário).
- Identifica a região que contém o código de barras.
- Analisa os módulos da imagem para recuperar o identificador.
- Valida o código extraído.
- Exibe o identificador EAN-8 encontrado.
- Informa quando o arquivo é inválido ou quando nenhum código de barras é encontrado.

### 3. Validação EAN-8
- Verifica a quantidade de dígitos.
- Verifica se todos os caracteres são numéricos.
- Calcula o dígito verificador utilizando os pesos do padrão EAN-8.
- Confirma se o identificador informado é válido.

## Estrutura dos arquivos

| Arquivo | Descrição |
|---|---|
| `ean8.h` | Cabeçalho com constantes, estrutura de imagem e protótipos das funções. |
| `ean8.c` | Implementação das funções de validação, codificação, decodificação e manipulação de imagens PBM. |
| `gerar.c` | Programa responsável pela geração do código de barras. |
| `extrair.c` | Programa responsável pela leitura da imagem e extração do identificador. |
| `README.md` | Documentação do projeto. |
| `.gitignore` | Arquivos e extensões ignorados pelo Git. |

## Tecnologias utilizadas

- Linguagem C
- GCC (compilador)
- Visual Studio Code
- Formato de imagem PBM (P1 e P4)
- Git e GitHub

## Compilação

Para compilar os programas, utilize os seguintes comandos no terminal:

**Gerador:**

```bash
gcc gerar.c ean8.c -o gerar.exe
```

**Extrator:**

```bash
gcc extrair.c ean8.c -o extrair.exe
```

## Como executar

### Gerar um código de barras

```bash
./gerar.exe 40170725
```

Parâmetros opcionais:

```bash
./gerar.exe IDENTIFICADOR [MARGEM] [LARGURA_AREA] [ALTURA] [ARQUIVO.pbm]
```

Exemplo:

```bash
./gerar.exe 40170725 4 3 50 codigo.pbm
```

### Extrair um código de barras

```bash
./extrair.exe codigo.pbm
```

O programa realizará a leitura da imagem e exibirá o identificador EAN-8 encontrado.

## Formatos PBM

O projeto trabalha com dois formatos:

- **P1:** formato PBM textual, utilizado na leitura de imagens.
- **P4:** formato PBM binário, utilizado na geração das imagens.

O suporte aos dois formatos permite trabalhar com imagens PBM em diferentes representações.

## Testes realizados

Foram realizados testes para verificar o funcionamento dos programas, incluindo:

- Geração de códigos EAN-8 válidos.
- Validação de identificadores inválidos.
- Extração de códigos gerados pelo próprio sistema.
- Leitura de imagens PBM nos formatos P1 e P4.
- Tratamento de arquivos inexistentes ou inválidos.
- Identificação de imagens sem código de barras.
- Verificação de arquivos já existentes antes da sobrescrita.
- Conferência visual dos dígitos apresentados abaixo das barras.

## Objetivo acadêmico

O projeto tem como finalidade aplicar conceitos de programação em linguagem C, manipulação de arquivos, alocação dinâmica de memória, estruturas de dados, modularização e processamento de imagens.

Além disso, busca demonstrar na prática o funcionamento do padrão EAN-8 por meio da geração e extração de códigos de barras.

---

**Projeto acadêmico desenvolvido em linguagem C.**
