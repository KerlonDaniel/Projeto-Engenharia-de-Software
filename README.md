# Sistema de Agendamento de Barbearia

Projeto de Engenharia de Software e Qualidade de Código desenvolvido para organizar agendamentos de barbearia, integrando especificação de requisitos, modelagem de dados (DFD) e suíte de testes unitários automatizados em C com **MinUnit**.

## Integrantes
* **Davi Paraizo**
* **Kerlon**

## Estrutura do Repositório
```text
├── 01_Planejamento.docx        # Escopo, objetivo e cronograma do projeto
├── 02_Casos_de_Teste.docx      # Roteiro inicial de casos de teste funcionais
├── 03_Documentacao.md          # Especificação detalhada de RF01–RF04 e RDD01–RDD03
├── 04_DFD.md                   # Diagrama de Fluxo de Dados (Mermaid)
├── 05_Dicionario_de_Dados.docx # Modelo relacional (Usuários, Serviços e Agendamentos)
├── REQUISITOS.xlsx             # Matriz de levantamento de requisitos
├── VALIDACAO.md                # Matriz de rastreabilidade entre requisitos e testes
├── main.c                      # Implementação das regras de negócio e validações
├── TesteProjetoBarbearia.c     # Suíte de testes unitários (MinUnit)
├── minunit.h                   # Biblioteca leve de asserções para testes em C
└── .gitignore                  # Filtro para ignorar binários (.o, .exe) no Git
```

## Como Executar os Testes Unitários (C / MinUnit)
No terminal (Git Bash ou PowerShell com GCC instalado):
```bash
gcc main.c TesteProjetoBarbearia.c -o TesteBarbearia
./TesteBarbearia
```
