/**
 * @file TesteProjetoBarbearia.c
 * @brief Suite Unificada de Testes Unitarios do Sistema de Barbearia com MinUnit
 * @details Reune todos os testes unitarios da equipe (precos, combos, casos de borda
 * de lista, validacao de usuario, horarios, conflitos de agenda, limite de 60 dias
 * e validacao de servicos ativos).
 *
 * @author Davi Paraizo
 * @author Kerlon
 *
 * @date 2026
 * @version 1.2.0
 */

#include <stdio.h>
#include <locale.h>
#include "minunit.h"

int validar_horario(int hora);
int validar_usuario(const char cpf[], const char senha[]);
double preco_servico(int codigo);
double calcular_total(const int codigos[], int quantidade);
int verificar_conflito_agenda(int barbeiro_solicitado, int dia_solicitado, int hora_solicitada,
int barbeiro_ocupado, int dia_ocupado, int hora_ocupada);
int validar_limite_agendamento(int dias_antecedencia);
int validar_servico_cadastro(int duracao_minutos, double preco, int ativo);

/* --- TESTES DE PRECO E CALCULO (EQUIPE) --- */

MU_TEST(teste_preco_servico){
	mu_assert(preco_servico(1)==25, "Erro no preco da sobrancelha");
	mu_assert(preco_servico(2)==35, "Erro no preco do corte");
	mu_assert(preco_servico(3)==25, "Erro no preco da barba");
	mu_assert(preco_servico(4)==50, "Erro no preco do Combo");
	mu_assert(preco_servico(5)==120, "Erro no preco do plano");
}

MU_TEST(teste_preco_erro){
	mu_assert(preco_servico(0)==-1, "Erro ao consultar o preco do servico (0)");
	mu_assert(preco_servico(99)==-1, "Erro ao consultar o preco do servico (99)");
}

MU_TEST(teste_calcular_servicos){
	int servicos[] = {1, 2}; 
	mu_assert(calcular_total(servicos, 2) == 50, "Erro na soma dos servicos com combo");
}

MU_TEST(teste_calcular_erro){
	int servicos[] = {1, 99};
	mu_assert(calcular_total(servicos, 2) == -1, "Erro ao somar servicos invalidos");
}

MU_TEST(teste_total_sem_desconto){
	int servicos[] = {2, 3};
	mu_assert(calcular_total(servicos, 2) == 60, "Erro no calculo sem desconto (corte + barba)");
}

MU_TEST(teste_total_combo_com_desconto){
	int servicos[] = {1, 2};
	mu_assert(calcular_total(servicos, 2) == 50, "Erro no combo sobrancelha + corte com desconto");
}

MU_TEST(teste_tres_servicos_com_desconto){
	int servicos[] = {1, 2, 3};
	mu_assert(calcular_total(servicos, 3) == 75, "Erro no calculo de 3 servicos com desconto");
}

MU_TEST(teste_total_invertido){
	int servicos[] = {2, 1};
	mu_assert(calcular_total(servicos, 2) == 50, "Erro no combo invertido {2, 1}");
}

MU_TEST(teste_total_servico_repetido){
	int servicos[] = {2, 2};
	mu_assert(calcular_total(servicos, 2) == 70, "Erro no calculo de servico repetido");
}

MU_TEST(teste_total_lista_vazia){
	int servicos[] = {0};
	mu_assert(calcular_total(servicos, 0) == 0, "Erro no calculo de lista vazia");
}

/* --- TESTES DE HORARIO E USUARIO --- */
MU_TEST(teste_validar_horario){
	mu_assert(validar_horario(8)==-1, "Erro deveria bloquear horario antes do expediente");
	mu_assert(validar_horario(9)==1, "Erro deveria aceitar horario de abertura (9h)");
	mu_assert(validar_horario(10)==1, "Erro deveria aceitar horario disponivel");
	mu_assert(validar_horario(12)==-1, "Erro deveria bloquear horario de almoco");
	mu_assert(validar_horario(19)==1, "Erro deveria aceitar ultimo horario do expediente (19h)");
	mu_assert(validar_horario(20)==-1, "Erro deveria bloquear horario depois do expediente");
}

MU_TEST(teste_validar_usuario){
	mu_assert(validar_usuario("12345678901", "senha123") == 1, "Erro deveria aceitar CPF com 11 digitos e senha com 8 caracteres");
	mu_assert(validar_usuario("123", "senha123") == -1, "Erro deveria bloquear CPF com menos de 11 digitos");
	mu_assert(validar_usuario("123456789012", "senha123") == -1, "Erro deveria bloquear CPF com mais de 11 digitos");
	mu_assert(validar_usuario("12345678901", "1234") == -1, "Erro deveria bloquear senha com menos de 8 caracteres");	    
}

/* --- NOVOS TESTES DE REGRAS DE NEGOCIO --- */

MU_TEST(teste_verificar_conflito_agenda){
	mu_assert(verificar_conflito_agenda(1, 15, 14, 1, 15, 14) == -1, "Erro deveria bloquear mesmo barbeiro, mesmo dia e mesma hora");
	mu_assert(verificar_conflito_agenda(2, 15, 14, 1, 15, 14) == 1, "Erro deveria permitir mesmo dia e hora se o barbeiro for diferente");
	mu_assert(verificar_conflito_agenda(1, 15, 15, 1, 15, 14) == 1, "Erro deveria permitir mesmo barbeiro e dia em horario livre diferente");
	mu_assert(verificar_conflito_agenda(1, 16, 14, 1, 15, 14) == 1, "Erro deveria permitir mesmo barbeiro e hora em dia diferente");
}

MU_TEST(teste_validar_limite_agendamento){
	mu_assert(validar_limite_agendamento(0) == 1, "Erro deveria permitir agendamento para o mesmo dia");
	mu_assert(validar_limite_agendamento(60) == 1, "Erro deveria permitir agendamento no limite de 60 dias");
	mu_assert(validar_limite_agendamento(61) == -1, "Erro deveria bloquear agendamento acima de 60 dias");
	mu_assert(validar_limite_agendamento(-1) == -1, "Erro deveria bloquear agendamento em data passada");
}

MU_TEST(teste_validar_servico_cadastro){
	mu_assert(validar_servico_cadastro(30, 25.0, 1) == 1, "Erro deveria aceitar servico ativo com duracao e preco validos");
	mu_assert(validar_servico_cadastro(0, 25.0, 1) == -1, "Erro deveria recusar servico com duracao zero");
	mu_assert(validar_servico_cadastro(30, 0.0, 1) == -1, "Erro deveria recusar servico com preco zero");
	mu_assert(validar_servico_cadastro(30, 25.0, 0) == -1, "Erro deveria bloquear servico inativo");
}

MU_TEST_SUITE(teste_suite){
	MU_RUN_TEST(teste_preco_servico);	
	MU_RUN_TEST(teste_preco_erro);
	MU_RUN_TEST(teste_calcular_servicos);
	MU_RUN_TEST(teste_calcular_erro);
	MU_RUN_TEST(teste_total_sem_desconto);
	MU_RUN_TEST(teste_total_combo_com_desconto);
	MU_RUN_TEST(teste_tres_servicos_com_desconto);
	MU_RUN_TEST(teste_total_invertido);
	MU_RUN_TEST(teste_total_servico_repetido);
	MU_RUN_TEST(teste_total_lista_vazia);
	MU_RUN_TEST(teste_validar_usuario);
	MU_RUN_TEST(teste_validar_horario);
	MU_RUN_TEST(teste_verificar_conflito_agenda);
	MU_RUN_TEST(teste_validar_limite_agendamento);
	MU_RUN_TEST(teste_validar_servico_cadastro);
}

int main (){
	setlocale(LC_CTYPE,"Portuguese");
	MU_RUN_SUITE(teste_suite);
	MU_REPORT();
	return MU_EXIT_CODE;
}
