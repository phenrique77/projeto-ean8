
#include "ean8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const char *L[10] = {
    "0001101", "0011001", "0010011", "0111101", "0100011",
    "0110001", "0101111", "0111011", "0110111", "0001011"
};

static const char *R[10] = {
    "1110010", "1100110", "1101100", "1000010", "1011100",
    "1001110", "1010000", "1000100", "1001000", "1110100"
};

int calcular_verificador(const char *s) {
    if (!s || strlen(s) < 7)
        return -1;

    int soma = 0;

    for (int i = 0; i < 7; i++) {
        if (!isdigit((unsigned char)s[i]))
            return -1;

        soma += (s[i] - '0') * ((i % 2 == 0) ? 3 : 1);
    }

    return (10 - soma % 10) % 10;
}

int validar_ean8(const char *s) {
    if (!s || strlen(s) != 8)
        return 0;

    for (int i = 0; i < 8; i++)
        if (!isdigit((unsigned char)s[i]))
            return 0;

    return calcular_verificador(s) == s[7] - '0';
}

int codificar_ean8(const char *s, char b[68]) {
    if (!validar_ean8(s))
        return 0;

    int p = 0;

    memcpy(b + p, "101", 3);
    p += 3;

    for (int i = 0; i < 4; i++) {
        memcpy(b + p, L[s[i] - '0'], 7);
        p += 7;
    }

    memcpy(b + p, "01010", 5);
    p += 5;

    for (int i = 4; i < 8; i++) {
        memcpy(b + p, R[s[i] - '0'], 7);
        p += 7;
    }

    memcpy(b + p, "101", 3);
    p += 3;

    b[p] = '\0';

    return p == 67;
}

int decodificar_bits(const char *b, char s[9]) {
    if (!b || strlen(b) != 67 ||
        strncmp(b, "101", 3) ||
        strncmp(b + 31, "01010", 5) ||
        strncmp(b + 64, "101", 3))
        return 0;

    int p = 3;

    for (int i = 0; i < 4; i++) {
        int d;

        for (d = 0; d < 10; d++)
            if (!strncmp(b + p, L[d], 7))
                break;

        if (d == 10)
            return 0;

        s[i] = '0' + d;
        p += 7;
    }

    p = 36;

    for (int i = 4; i < 8; i++) {
        int d;

        for (d = 0; d < 10; d++)
            if (!strncmp(b + p, R[d], 7))
                break;

        if (d == 10)
            return 0;

        s[i] = '0' + d;
        p += 7;
    }

    s[8] = '\0';

    return validar_ean8(s);
}

static int nextint(FILE *f, int *v) {
    int c;

    do {
        c = fgetc(f);

        if (c == '#')
            while (c != '\n' && c != EOF)
                c = fgetc(f);

    } while (isspace(c));

    if (c == EOF)
        return 0;

    ungetc(c, f);

    return fscanf(f, "%d", v) == 1;
}

int ler_pbm(const char *nome, Image *im) {
    if (!nome || !im)
        return 0;

    im->pixels = NULL;
    im->width = im->height = 0;

    FILE *f = fopen(nome, "rb");

    if (!f)
        return 0;

    char tipo[3] = {0};
    int w, h;

    if (fscanf(f, "%2s", tipo) != 1 ||
        (strcmp(tipo, "P1") && strcmp(tipo, "P4")) ||
        !nextint(f, &w) ||
        !nextint(f, &h) ||
        w <= 0 ||
        h <= 0 ||
        (long long)w * h > 100000000LL) {

        fclose(f);
        return 0;
    }

    unsigned char *px = malloc((size_t)w * h);

    if (!px) {
        fclose(f);
        return 0;
    }

    if (strcmp(tipo, "P1") == 0) {
        for (long long i = 0; i < (long long)w * h; i++) {
            int bit;

            if (!nextint(f, &bit) || (bit != 0 && bit != 1)) {
                free(px);
                fclose(f);
                return 0;
            }

            px[i] = (unsigned char)bit;
        }
    } else {
        int c = fgetc(f);

        if (c == EOF || !isspace((unsigned char)c)) {
            free(px);
            fclose(f);
            return 0;
        }

        if (c == '\r') {
            int seguinte = fgetc(f);

            if (seguinte != '\n' && seguinte != EOF)
                ungetc(seguinte, f);
        }

        int bytes_linha = (w + 7) / 8;

        for (int y = 0; y < h; y++) {
            for (int bx = 0; bx < bytes_linha; bx++) {
                int byte = fgetc(f);

                if (byte == EOF) {
                    free(px);
                    fclose(f);
                    return 0;
                }

                for (int bit = 0; bit < 8; bit++) {
                    int x = bx * 8 + bit;

                    if (x < w)
                        px[(size_t)y * w + x] =
                            (byte >> (7 - bit)) & 1;
                }
            }
        }
    }

    fclose(f);

    im->width = w;
    im->height = h;
    im->pixels = px;

    return 1;
}

void liberar_imagem(Image *im) {
    if (im) {
        free(im->pixels);
        im->pixels = NULL;
        im->width = im->height = 0;
    }
}

int salvar_pbm(const char *nome, const Image *im) {
    if (!nome || !im || !im->pixels ||
        im->width <= 0 || im->height <= 0)
        return 0;

    FILE *f = fopen(nome, "wb");

    if (!f)
        return 0;

    fprintf(f, "P4\n%d %d\n", im->width, im->height);

    int bytes_linha = (im->width + 7) / 8;

    for (int y = 0; y < im->height; y++) {
        for (int bx = 0; bx < bytes_linha; bx++) {
            unsigned char byte = 0;

            for (int bit = 0; bit < 8; bit++) {
                int x = bx * 8 + bit;

                if (x < im->width &&
                    im->pixels[(size_t)y * im->width + x])
                    byte |= 1 << (7 - bit);
            }

            if (fputc(byte, f) == EOF) {
                fclose(f);
                return 0;
            }
        }
    }

    return fclose(f) == 0;
}
