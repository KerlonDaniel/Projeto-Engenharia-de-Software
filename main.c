/**
 * @file main.c
 * @brief Implementacao das regras de negocio e validacoes do Sistema de Barbearia
 * @author Davi Paraizo
 * @author Kerlon
 * @date 2026
 */

#include <string.h>

int validar_horario(int hora) {
    if (hora < 9 || hora > 19 || hora == 12) {
        return -1;
    }
    return 1;
}

int validar_usuario(const char cpf[], const char senha[]) {
    if (cpf == NULL || senha == NULL) {
        return -1;
    }
    if (strlen(cpf) != 11) {
        return -1;
    }
    if (strlen(senha) < 8) {
        return -1;
    }
    return 1;
}

double preco_servico(int codigo) {
    switch (codigo) {
        case 1: return 25.0;  /* Sobrancelha */
        case 2: return 35.0;  /* Corte */
        case 3: return 25.0;  /* Barba */
        case 4: return 50.0;  /* Combo */
        case 5: return 120.0; /* Plano Mensal */
        default: return -1.0;
    }
}

double calcular_total(const int codigos[], int quantidade) {
    if (quantidade <= 0 || codigos == NULL) {
        return 0.0;
    }

    double total = 0.0;
    int tem_sobrancelha = 0;
    int tem_corte = 0;

    for (int i = 0; i < quantidade; i++) {
        double p = preco_servico(codigos[i]);
        if (p < 0) {
            return -1.0;
        }
        total += p;
        if (codigos[i] == 1) tem_sobrancelha++;
        if (codigos[i] == 2) tem_corte++;
    }

    /* Desconto de combo: Sobrancelha (25) + Corte (35) = 60 -> 50 */
    if (quantidade == 2 && tem_sobrancelha == 1 && tem_corte == 1) {
        total -= 10.0;
    }

    return total;
}

int verificar_conflito_agenda(int barbeiro_solicitado, int dia_solicitado, int hora_solicitada,
                              int barbeiro_ocupado, int dia_ocupado, int hora_ocupada) {
    if (barbeiro_solicitado == barbeiro_ocupado &&
        dia_solicitado == dia_ocupado &&
        hora_solicitada == hora_ocupada) {
        return -1;
    }
    return 1;
}

int validar_limite_agendamento(int dias_antecedencia) {
    if (dias_antecedencia < 0 || dias_antecedencia > 60) {
        return -1;
    }
    return 1;
}

int validar_servico_cadastro(int duracao_minutos, double preco, int ativo) {
    if (duracao_minutos <= 0 || preco <= 0.0 || ativo != 1) {
        return -1;
    }
    return 1;
}
