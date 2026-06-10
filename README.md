# AgenciaMalloc
Agência Malloc: Sistema bancário (CRUD) desenvolvido em C. Utiliza manipulação direta de arquivos binários e matemática de ponteiros para operações de alta performance no disco rígido.

# 🦈 Agência Malloc - Banco de Dados Binário em C

Projeto acadêmico desenvolvido durante o curso de Análise e Desenvolvimento de Sistemas. O sistema simula as operações fundamentais de uma agência bancária utilizando a linguagem C, com forte foco em persistência eficiente e gestão de dados em baixo nível.

Diferente de aplicações que dependem de SGBDs externos, a **Agência Malloc** constrói o seu próprio banco de dados do zero através de um arquivo binário (`.bin`). O sistema utiliza registros de tamanho fixo e operações diretas de disco, garantindo acesso imediato a qualquer conta sem a necessidade de varrer o arquivo inteiro.

### 🚀 Principais Conceitos Aplicados
* **Acesso Aleatório (Random Access):** Uso de `fseek()` para calcular coordenadas exatas de bytes no disco rígido.
* **Leitura e Escrita em Bloco:** Uso de `fread()` e `fwrite()` para transferir `structs` entre a memória RAM e o HD de forma instantânea.
* **Exclusão Lógica:** Implementação de *soft-delete* utilizando valores booleanos, preservando a integridade estrutural do arquivo binário (nenhuma conta precisa ser apagada fisicamente).
* **Operações CRUD:** Criação, leitura e atualização de saldos sobrescrevendo dados em posições específicas.
