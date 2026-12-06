
#include "ean8.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

static int positivo(const char *s, int *v) {
    char *e;
    errno = 0;

    long n = strtol(s, &e, 10);

    if (errno || !*s || *e || n <= 0 || n > 100000)
        return 0;

    *v = (int)n;

    return 1;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 6) {
        fprintf(stderr, "Uso: %s IDENTIFICADOR [MARGEM] [LARGURA_AREA] [ALTURA] [ARQUIVO.pbm]\n", argv[0]);
        return 1;
    }

    if (!validar_ean8(argv[1])) {
        fprintf(stderr, "Identificador invalido: informe 8 digitos e verificador correto.\n");
        return 1;
    }

    int m = 4, mod = 3, h = 50;

    if ((argc > 2 && !positivo(argv[2], &m)) ||
        (argc > 3 && !positivo(argv[3], &mod)) ||
        (argc > 4 && !positivo(argv[4], &h))) {
        fprintf(stderr, "Argumentos numericos invalidos.\n");
        return 1;
    }

    const char *nome = argc == 6 ? argv[5] : "codigo.pbm";

    char bits[68];

    codificar_ean8(argv[1], bits);

    long long w = 67LL * mod + 2LL * m;
    long long ht = (long long)h + 6LL * mod + 2LL * m;

    if (w > 100000 || ht > 100000 || w * ht > 100000000LL) {
        fprintf(stderr, "Dimensoes muito grandes.\n");
        return 1;
    }

    FILE *old = fopen(nome, "r");

    if (old) {
        fclose(old);

        char resp[16];

        printf("Arquivo %s ja existe. Sobrescrever? (s/n): ", nome);

        if (!fgets(resp, sizeof resp, stdin) ||
            (resp[0] != 's' && resp[0] != 'S')) {
            fprintf(stderr, "Arquivo resultante ja existe.\n");
            return 1;
        }
    }

    Image im = {(int)w, (int)ht, NULL};

    im.pixels = calloc((size_t)im.width * im.height, 1);

    if (!im.pixels) {
        fprintf(stderr, "Memoria insuficiente.\n");
        return 1;
    }

    for (int y = m; y < m + h; y++)
        for (int i = 0; i < 67; i++)
            if (bits[i] == '1')
                for (int dx = 0; dx < mod; dx++)
                    im.pixels[(size_t)y * im.width + m + i * mod + dx] = 1;

    static const char *digitos[10][5] = {
        {"111", "101", "101", "101", "111"},
        {"010", "110", "010", "010", "111"},
        {"111", "001", "111", "100", "111"},
        {"111", "001", "111", "001", "111"},
        {"101", "101", "111", "001", "001"},
        {"111", "100", "111", "001", "111"},
        {"111", "100", "111", "101", "111"},
        {"111", "001", "010", "010", "010"},
        {"111", "101", "111", "101", "111"},
        {"111", "101", "111", "001", "111"}
    };

    int largura_texto = 31 * mod;
    int inicio_x = (im.width - largura_texto) / 2;
    int inicio_y = m + h + mod;

    for (int d = 0; d < 8; d++) {
        int numero = argv[1][d] - '0';
        int base_x = inicio_x + d * 4 * mod;

        for (int linha = 0; linha < 5; linha++) {
            for (int coluna = 0; coluna < 3; coluna++) {
                if (digitos[numero][linha][coluna] == '1') {
                    for (int dy = 0; dy < mod; dy++) {
                        for (int dx = 0; dx < mod; dx++) {
                            int x = base_x + coluna * mod + dx;
                            int y = inicio_y + linha * mod + dy;

                            im.pixels[(size_t)y * im.width + x] = 1;
                        }
                    }
                }
            }
        }
    }

    int ok = salvar_pbm(nome, &im);

    liberar_imagem(&im);

    if (!ok) {
        fprintf(stderr, "Nao foi possivel criar o PBM.\n");
        return 1;
    }

    printf("Codigo %s gerado em %s.\n", argv[1], nome);

    return 0;
}
