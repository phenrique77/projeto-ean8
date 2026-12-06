#include "ean8.h"
#include <stdio.h>

static int localizar(const Image *im, char codigo[9]) {
    for (int y = 0; y < im->height; y++) {
        int a = 0, z = im->width - 1;

        while (a < im->width && !im->pixels[(size_t)y * im->width + a])
            a++;

        while (z >= a && !im->pixels[(size_t)y * im->width + z])
            z--;

        int largura = z - a + 1;

        if (largura <= 0 || largura % 67)
            continue;

        int mod = largura / 67;
        char bits[68];

        for (int i = 0; i < 67; i++)
            bits[i] = im->pixels[(size_t)y * im->width + a + i * mod + mod / 2] ? '1' : '0';

        bits[67] = '\0';

        if (decodificar_bits(bits, codigo))
            return 1;
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s ARQUIVO.pbm\n", argv[0]);
        return 1;
    }

    Image im;

    if (!ler_pbm(argv[1], &im)) {
        fprintf(stderr, "Arquivo invalido ou inexistente.\n");
        return 1;
    }

    char codigo[9];
    int ok = localizar(&im, codigo);

    liberar_imagem(&im);

    if (!ok) {
        fprintf(stderr, "Codigo de barras nao encontrado.\n");
        return 1;
    }

    puts(codigo);

    return 0;
}