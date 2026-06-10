#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int numeroConta;
    char nome[50];
    char cpf[15];
    double saldo;
    bool ativa;   
} Conta;

int main() {
    int opcao;

    FILE *arquivo = fopen("banco.bin", "rb+");
    if (arquivo == NULL) {
        arquivo = fopen("banco.bin", "wb+");
         if (arquivo == NULL) {
            printf("Erro critico: Nao foi possivel criar o banco de dados!\n");
            return 1;
        }
    }

    do {
        printf("\n--- Bem vindo a Agencia Malloc ---\n");
        printf("1. Cadastrar um novo cliente\n");
        printf("2. Consultar um cliente pelo numero da conta\n");
        printf("3. Atualizar o saldo de um cliente\n");
        printf("4. Remover conta de um cliente\n");
        printf("5. Listar todos os clientes\n");
        printf("6. Restaurar a leitura do arquivo\n");
        printf("7. Encerrar\n");
        printf("Escolha uma opcao: ");
        scanf("%d%*c", &opcao);
        
        switch (opcao) {
            case 1: {
                printf("\n--- Cadastro de Clientes ---\n");
                Conta novaConta; 
                
                printf("Digite o numero da conta (Posicao): ");
                scanf("%d%*c", &novaConta.numeroConta);
                
                printf("Digite o nome: ");
                fgets(novaConta.nome, sizeof(novaConta.nome), stdin);
                novaConta.nome[strcspn(novaConta.nome, "\n")] = '\0';
                
                printf("Digite o CPF: ");
                fgets(novaConta.cpf, sizeof(novaConta.cpf), stdin);
                novaConta.cpf[strcspn(novaConta.cpf, "\n")] = '\0'; 
                
                printf("Digite o saldo inicial: ");
                scanf("%lf%*c", &novaConta.saldo);
                
                novaConta.ativa = true;
                
                fseek(arquivo, (novaConta.numeroConta - 1) * sizeof(Conta), SEEK_SET);
                fwrite(&novaConta, sizeof(Conta), 1, arquivo);
                
                printf("Cliente %s cadastrado e guardado com sucesso!\n", novaConta.nome);
                break;
            }
            case 2: {
                printf("\n--- Consultar Cliente ---\n");
                int numBusca;
                Conta ContaLida;
                
                printf("Digite o numero da conta que deseja buscar: ");
                scanf("%d%*c", &numBusca);
                
                fseek(arquivo, (numBusca - 1) * sizeof(Conta), SEEK_SET);
                
                if (fread(&ContaLida, sizeof(Conta), 1, arquivo) == 1) {
                    if (ContaLida.ativa == true) {
                        printf("\n--- Dados da Conta ---\n");
                        printf("Conta: %d\n", ContaLida.numeroConta);
                        printf("Nome: %s\n", ContaLida.nome);
                        printf("CPF: %s\n", ContaLida.cpf);
                        printf("Saldo: R$ %.2lf\n", ContaLida.saldo);
                        printf("------------------------\n");
                    } else {
                        printf("Aviso: Esta conta foi encerrada e nao esta mais ativa.\n");
                    }
                } else {
                    printf("Erro: Conta %d nao existe no banco de dados.\n", numBusca);
                }
                break;
            }
            case 3: {
                printf("\n--- Atualizar Saldo ---\n");
                int numBusca;
                Conta contaAtualiza;

                printf("Digite o numero da conta que deseja atualizar: ");
                scanf("%d%*c", &numBusca);

                fseek(arquivo, (numBusca - 1) * sizeof(Conta), SEEK_SET);

                if (fread(&contaAtualiza, sizeof(Conta), 1, arquivo) == 1) {
                    if (contaAtualiza.ativa == true) {
                        printf("Saldo atual: R$ %.2lf\n", contaAtualiza.saldo);

                        double valor;
                        printf("Digite o valor para depositar (ou negativo para sacar): ");
                        scanf("%lf%*c", &valor);

                        contaAtualiza.saldo += valor; 

                        fseek(arquivo, (numBusca - 1) * sizeof(Conta), SEEK_SET);
                        fwrite(&contaAtualiza, sizeof(Conta), 1, arquivo);

                        printf("Saldo atualizado com sucesso! Novo saldo: R$ %.2lf\n", contaAtualiza.saldo);
                    } else {
                        printf("Aviso: Esta conta foi encerrada e nao pode ser atualizada.\n");
                    }
                } else {
                    printf("Erro: Conta %d nao existe no banco de dados.\n", numBusca);
                }
                break;
            }
            case 4: {
                printf("\n--- Remover Conta ---\n");
                int numBusca;
                Conta contaRemover;

                printf("Digite o numero da conta que deseja remover: ");
                scanf("%d%*c", &numBusca);

                fseek(arquivo, (numBusca - 1) * sizeof(Conta), SEEK_SET);

                if (fread(&contaRemover, sizeof(Conta), 1, arquivo) == 1) {
                    if (contaRemover.ativa == true) {
                        
                        contaRemover.ativa = false; 

                        fseek(arquivo, (numBusca - 1) * sizeof(Conta), SEEK_SET);
                        fwrite(&contaRemover, sizeof(Conta), 1, arquivo);

                        printf("Conta %d encerrada com sucesso! (Foi de Vasco)\n", numBusca);
                    } else {
                        printf("Aviso: Esta conta ja foi encerrada anteriormente.\n");
                    }
                } else {
                    printf("Erro: Conta %d nao existe no banco de dados.\n", numBusca);
                }
                break;
            }
            case 5: {
                printf("\n--- Lista de Todos os Clientes ---\n");
                Conta contaListar;
                int contador = 0;

                rewind(arquivo); 

                while (fread(&contaListar, sizeof(Conta), 1, arquivo) == 1) {
                    
                    if (contaListar.ativa == true) {
                        printf("Conta: %d | Nome: %s | CPF: %s | Saldo: R$ %.2lf\n", 
                               contaListar.numeroConta, contaListar.nome, contaListar.cpf, contaListar.saldo);
                        contador++;
                    }
                }
                if (contador == 0) {
                    printf("Nenhum cliente ativo encontrado no banco de dados.\n");
                } else {
                    printf("----------------------------------\n");
                    printf("Total de clientes ativos: %d\n", contador);
                }
                break;
            }
            case 6: {
                printf("\n--- Restaurando ponteiro de leitura... ---\n");
                rewind(arquivo);
                printf("O ponteiro de leitura foi restaurado para o inicio do arquivo com sucesso.\n"); 
                break;
            }
            case 7: {
                printf("\nFechando a Agencia Malloc. Até logo!");
                break;
            }
            default:
                printf("Opcao invalida! Digite um numero de 1 a 7");
        }
    }while (opcao != 7);

    fclose(arquivo);

    return 0;
}