# Documentação de Especificação - Sistema de Agendamento de Barbearia

## 1. Descrição do Projeto
O sistema organiza os agendamentos de uma barbearia, permitindo que clientes ou recepcionistas solicitem horários escolhendo o serviço e o barbeiro desejado, enquanto o motor de regras valida disponibilidade, expediente e integridade dos cadastros.

## 2. Requisitos Funcionais (RF)
| Código | Nome | Descrição |
| :--- | :--- | :--- |
| **RF01** | Cadastro de Usuários | Permitir o registro de clientes e barbeiros com validação de CPF (11 dígitos), telefone e senha (mínimo 8 caracteres). |
| **RF02** | Agendar Serviços | Permitir agendar serviços vinculando cliente, barbeiro, serviço, data (até 60 dias de antecedência) e horário. |
| **RF03** | Cadastrar Serviços | Permitir o cadastro de serviços com nome, descrição, preço positivo, duração em minutos e status ativo/inativo. |
| **RF04** | Cálculo de Serviços e Combos | Calcular o valor total de um ou mais serviços, aplicando desconto automático de combo (ex: Corte + Sobrancelha = R$ 50,00). |

## 3. Regras de Negócio (RDD)
| Código | Regra | Critério de Validação |
| :--- | :--- | :--- |
| **RDD01** | Bloqueio de Conflito | Não permitir horários sobrepostos para o mesmo barbeiro na mesma data. |
| **RDD02** | Horário de Expediente | Aceitar agendamentos apenas entre 09h e 19h, bloqueando o horário de almoço (12h). |
| **RDD03** | Janela de Antecedência | Permitir agendamentos para o mesmo dia (0 dias) até o limite máximo de 60 dias futuros. |
