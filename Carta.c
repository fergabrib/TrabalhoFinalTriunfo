#include <stdio.h>

struct Carta {
    char estado;                  // Ex: 'A', 'B', ...
    char codigo[4];               // Ex: "A01"
    char nomeCidade[50];          // Ex: "São Paulo"
    unsigned long int populacao;  // Suporta números grandes
    float area;                   // Ex: 1521.11
    float pib;                    // Ex: 699.28 (em bilhões)
    int pontosTuristicos;         // Ex: 50

    // Atributos calculados
    float densidadePopulacional;
    float pibPerCapita;
    float superPoder;
};

// Função para calcular os atributos derivados
void calcularAtributos(struct Carta *carta) {
    carta->densidadePopulacional = carta->populacao / carta->area;
    carta->pibPerCapita = (carta->pib * 1000000000.0f) / carta->populacao;
    carta->superPoder =
        (float)carta->populacao +
        carta->area +
        (carta->pib * 1000000000.0f) +
        carta->pontosTuristicos +
        carta->pibPerCapita +
        (1.0f / carta->densidadePopulacional); // inverso da densidade
}

// Função para exibir menu de atributos
void exibirMenu(int excluir) {
    printf("\nEscolha um atributo:\n");
    if (excluir != 1) printf("1 - População\n");
    if (excluir != 2) printf("2 - Área\n");
    if (excluir != 3) printf("3 - PIB\n");
    if (excluir != 4) printf("4 - Pontos Turísticos\n");
    if (excluir != 5) printf("5 - Densidade Populacional\n");
    if (excluir != 6) printf("6 - PIB per Capita\n");
    if (excluir != 7) printf("7 - Super Poder\n");
    printf("Opção: ");
}

// Função para obter o valor de um atributo de uma carta
float obterValor(struct Carta c, int opcao) {
    switch (opcao) {
        case 1: return c.populacao;
        case 2: return c.area;
        case 3: return c.pib;
        case 4: return c.pontosTuristicos;
        case 5: return c.densidadePopulacional;
        case 6: return c.pibPerCapita;
        case 7: return c.superPoder;
        default: return -1; // erro
    }
}

// Função para obter o nome do atributo
const char* nomeAtributo(int opcao) {
    switch (opcao) {
        case 1: return "População";
        case 2: return "Área";
        case 3: return "PIB";
        case 4: return "Pontos Turísticos";
        case 5: return "Densidade Populacional";
        case 6: return "PIB per Capita";
        case 7: return "Super Poder";
        default: return "Inválido";
    }
}

int main() {
    struct Carta carta1, carta2;
    int escolha1, escolha2;

    // ================== Carta 1 ==================
    printf("=== Cadastro da Carta 1 ===\n");
    printf("Digite o Estado (A-H): ");
    scanf(" %c", &carta1.estado);

    printf("Digite o Código da Carta (ex: A01): ");
    scanf("%s", carta1.codigo);

    printf("Digite o Nome da Cidade: ");
    scanf(" %[^\n]", carta1.nomeCidade);

    printf("Digite a População: ");
    scanf("%lu", &carta1.populacao);

    printf("Digite a Área em km²: ");
    scanf("%f", &carta1.area);

    printf("Digite o PIB (em bilhões de reais): ");
    scanf("%f", &carta1.pib);

    printf("Digite o Número de Pontos Turísticos: ");
    scanf("%d", &carta1.pontosTuristicos);

    calcularAtributos(&carta1);

    // ================== Carta 2 ==================
    printf("\n=== Cadastro da Carta 2 ===\n");
    printf("Digite o Estado (A-H): ");
    scanf(" %c", &carta2.estado);

    printf("Digite o Código da Carta (ex: B03): ");
    scanf("%s", carta2.codigo);

    printf("Digite o Nome da Cidade: ");
    scanf(" %[^\n]", carta2.nomeCidade);

    printf("Digite a População: ");
    scanf("%lu", &carta2.populacao);

    printf("Digite a Área em km²: ");
    scanf("%f", &carta2.area);

    printf("Digite o PIB (em bilhões de reais): ");
    scanf("%f", &carta2.pib);

    printf("Digite o Número de Pontos Turísticos: ");
    scanf("%d", &carta2.pontosTuristicos);

    calcularAtributos(&carta2);

    // ================== Escolha dos atributos ==================
    printf("\n=== Escolha dos Atributos ===\n");
    exibirMenu(0);
    scanf("%d", &escolha1);

    exibirMenu(escolha1);
    scanf("%d", &escolha2);

    // ================== Comparação ==================
    float valor1_c1 = obterValor(carta1, escolha1);
    float valor1_c2 = obterValor(carta2, escolha1);
    float valor2_c1 = obterValor(carta1, escolha2);
    float valor2_c2 = obterValor(carta2, escolha2);

    int vencedor1, vencedor2;

    // Regra: menor vence apenas na Densidade Populacional
    vencedor1 = (escolha1 == 5) ? (valor1_c1 < valor1_c2) : (valor1_c1 > valor1_c2);
    vencedor2 = (escolha2 == 5) ? (valor2_c1 < valor2_c2) : (valor2_c1 > valor2_c2);

    float soma_c1 = valor1_c1 + valor2_c1;
    float soma_c2 = valor1_c2 + valor2_c2;

    printf("\n=== Resultado da Comparação ===\n");
    printf("Carta 1 (%s): %s = %.2f, %s = %.2f, Soma = %.2f\n",
           carta1.nomeCidade, nomeAtributo(escolha1), valor1_c1,
           nomeAtributo(escolha2), valor2_c1, soma_c1);

    printf("Carta 2 (%s): %s = %.2f, %s = %.2f, Soma = %.2f\n",
           carta2.nomeCidade, nomeAtributo(escolha1), valor1_c2,
           nomeAtributo(escolha2), valor2_c2, soma_c2);

    if (soma_c1 > soma_c2) {
        printf("\n>>> Carta 1 (%s) venceu! <<<\n", carta1.nomeCidade);
    } else if (soma_c2 > soma_c1) {
        printf("\n>>> Carta 2 (%s) venceu! <<<\n", carta2.nomeCidade);
    } else {
        printf("\n>>> Empate! <<<\n");
    }

    return 0;
}
