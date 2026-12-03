# Diagrama de Fluxo de Dados (DFD) - Agendamento de Barbearia

```mermaid
flowchart LR
    Cliente[Cliente / Recepcionista] -->|Dados do cliente| P1((1.0 Cadastrar Usuários))
    Admin[Administrador] -->|Dados do barbeiro| P1
    P1 -->|Registro| D1[(D1 | Usuários)]

    Admin -->|Dados do serviço| P2((2.0 Cadastrar Serviços))
    P2 -->|Registro| D2[(D2 | Serviços)]

    Cliente -->|Pedido de horário| P3((3.0 Gerenciar Agendamentos))
    D1 -->|Clientes e barbeiros| P3
    D2 -->|Serviço, preço e duração| P3
    D3[(D3 | Agendamentos)] -->|Horários ocupados| P3
    P3 -->|Novo agendamento| D3
    P3 -->|Confirmação ou Conflito| Cliente
```
