#ifndef EAN8_H
#define EAN8_H

#define EAN8_DIGITS 8
#define EAN8_MODULES 67

typedef struct {
    int width, height;
    unsigned char *pixels;
} Image;

int calcular_verificador(const char *sete);

int validar_ean8(const char *codigo);

int codificar_ean8(const char *codigo, char bits[EAN8_MODULES + 1]);

int decodificar_bits(const char *bits, char codigo[EAN8_DIGITS + 1]);

int ler_pbm(const char *nome, Image *img);

void liberar_imagem(Image *img);

int salvar_pbm(const char *nome, const Image *img);

#endif
