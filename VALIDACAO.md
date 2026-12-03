# Matriz de Validação e Rastreabilidade - Sistema de Agendamento de Barbearia

| ID | Requisito | Cenário de Teste | Dados de Entrada | Resultado Esperado | Função Unitária (`TesteProjetoBarbearia.c`) | Status |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **CT01** | RF01 | Cadastro válido de usuário | CPF: `12345678901`, Senha: `senha123` | Usuário aceito (`1`) | `teste_validar_usuario` | Validado |
| **CT02** | RF01 | Cadastro inválido (CPF curto/senha curta) | CPF: `123`, Senha: `1234` | Cadastro bloqueado (`-1`) | `teste_validar_usuario` | Validado |
| **CT03** | RF03 | Cadastro válido de serviço | Duração: `30`, Preço: `25.0`, Ativo: `1` | Serviço aceito (`1`) | `teste_validar_servico_cadastro` | Validado |
| **CT04** | RF03 | Cadastro inválido (preço/duração zero ou inativo) | Duração: `0`, Preço: `0.0`, Ativo: `0` | Cadastro bloqueado (`-1`) | `teste_validar_servico_cadastro` | Validado |
| **CT05** | RF02 | Agendamento em horário livre | Barbeiro `1`, Dia `15`, Hora `15` (ocupado às `14`) | Agendamento permitido (`1`) | `teste_verificar_conflito_agenda` | Validado |
| **CT06** | RDD01 | Conflito de horário para o mesmo barbeiro | Barbeiro `1`, Dia `15`, Hora `14` (já ocupado) | Conflito bloqueado (`-1`) | `teste_verificar_conflito_agenda` | Validado |
| **CT07** | RDD02 | Validação de expediente e horário de almoço | Horas: `8h`, `12h` (almoço), `20h` | Horários bloqueados (`-1`) | `teste_validar_horario` | Validado |
| **CT08** | RDD03 | Limite de antecedência de 60 dias | Dias: `-1` (passado) e `61` (futuro) | Agendamento bloqueado (`-1`) | `teste_validar_limite_agendamento` | Validado |
| **CT09** | RF04 | Cálculo de combo com desconto | Serviços `{1, 2}` (Sobrancelha + Corte) | Total `R$ 50,00` | `teste_total_combo_com_desconto` | Validado |
