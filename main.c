/*
 * ARQUIVO: main.c
 * Sistema Bancário Básico em C
 * Trabalho Prático de Algoritmos e Programação
 * 
 * COMPILAÇÃO: gcc -o banco main.c -Wall
 * EXECUÇÃO: ./banco
 * 
 * Este arquivo contém toda a implementação do sistema bancário.
 * Pode ser dividido em múltiplos arquivos (conta.h, conta.c, main.c)
 * mas foi mantido em um único arquivo para facilitar a compilação.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Constantes
#define MAX_CONTAS 100
#define TAM_NOME 100
#define TAM_CPF 15
#define TAM_AGENCIA 10
#define TAM_TELEFONE 20
#define ATIVA 1
#define ENCERRADA 0

// Estrutura da conta
typedef struct {
    int numero;
    char nome[TAM_NOME];
    char cpf[TAM_CPF];
    char agencia[TAM_AGENCIA];
    char telefone[TAM_TELEFONE];
    double saldo;
    int status;
} Conta;

// Protótipos das funções
int encontrar_conta_por_numero(const Conta contas[], int qtd, int numero);
int encontrar_conta_por_cpf(const Conta contas[], int qtd, const char* cpf);
int abrir_conta(Conta contas[], int* qtd, int proximo_numero, const char* nome, 
                const char* cpf, const char* agencia, const char* telefone);
int depositar(Conta contas[], int qtd, int numero, double valor);
int sacar(Conta contas[], int qtd, int numero, double valor);
int transferir(Conta contas[], int qtd, int origem, int destino, double valor);
int atualizar_contato(Conta contas[], int qtd, int numero, 
                      const char* novo_telefone, const char* nova_agencia);
int encerrar_conta(Conta contas[], int qtd, int numero);
void listar_contas(const Conta contas[], int qtd, int filtro_status);
void mostrar_dados(const Conta* c);
void limpar_buffer();
int validar_cpf(const char* cpf);

// Função para limpar buffer de entrada
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Função para validar formato básico de CPF
int validar_cpf(const char* cpf) {
    int i, digitos = 0;
    for (i = 0; cpf[i] != '\0'; i++) {
        if (isdigit(cpf[i])) digitos++;
    }
    return digitos == 11;
}

// Encontra conta por número
int encontrar_conta_por_numero(const Conta contas[], int qtd, int numero) {
    for (int i = 0; i < qtd; i++) {
        if (contas[i].numero == numero) {
            return i;
        }
    }
    return -1;
}

// Encontra conta por CPF
int encontrar_conta_por_cpf(const Conta contas[], int qtd, const char* cpf) {
    for (int i = 0; i < qtd; i++) {
        if (strcmp(contas[i].cpf, cpf) == 0) {
            return i;
        }
    }
    return -1;
}

// Abre uma nova conta
int abrir_conta(Conta contas[], int* qtd, int proximo_numero, const char* nome,
                const char* cpf, const char* agencia, const char* telefone) {
    
    // Verifica se o vetor está cheio
    if (*qtd >= MAX_CONTAS) {
        printf("Erro: Limite de contas atingido.\n");
        return 0;
    }
    
    // Valida CPF
    if (!validar_cpf(cpf)) {
        printf("Erro: CPF invalido. Deve conter 11 digitos.\n");
        return 0;
    }
    
    // Verifica se CPF já existe em conta ativa
    int idx = encontrar_conta_por_cpf(contas, *qtd, cpf);
    if (idx != -1 && contas[idx].status == ATIVA) {
        printf("Erro: Ja existe uma conta ativa com este CPF.\n");
        return 0;
    }
    
    // Cria a nova conta
    Conta nova;
    nova.numero = proximo_numero;
    strncpy(nova.nome, nome, TAM_NOME - 1);
    nova.nome[TAM_NOME - 1] = '\0';
    strncpy(nova.cpf, cpf, TAM_CPF - 1);
    nova.cpf[TAM_CPF - 1] = '\0';
    strncpy(nova.agencia, agencia, TAM_AGENCIA - 1);
    nova.agencia[TAM_AGENCIA - 1] = '\0';
    strncpy(nova.telefone, telefone, TAM_TELEFONE - 1);
    nova.telefone[TAM_TELEFONE - 1] = '\0';
    nova.saldo = 0.0;
    nova.status = ATIVA;
    
    contas[*qtd] = nova;
    (*qtd)++;
    
    printf("Conta aberta com sucesso! Numero da conta: %d\n", proximo_numero);
    return 1;
}

// Deposita valor em uma conta
int depositar(Conta contas[], int qtd, int numero, double valor) {
    if (valor <= 0) {
        printf("Erro: Valor de deposito deve ser maior que zero.\n");
        return 0;
    }
    
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf("Erro: Conta nao encontrada.\n");
        return 0;
    }
    
    if (contas[idx].status == ENCERRADA) {
        printf("Erro: Não e possivel depositar em conta encerrada.\n");
        return 0;
    }
    
    contas[idx].saldo += valor;
    printf("Deposito realizado com sucesso! Novo saldo: R$ %.2f\n", contas[idx].saldo);
    return 1;
}

// Saca valor de uma conta
int sacar(Conta contas[], int qtd, int numero, double valor) {
    if (valor <= 0) {
        printf("Erro: Valor de saque deve ser maior que zero.\n");
        return 0;
    }
    
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf("Erro: Conta nao encontrada.\n");
        return 0;
    }
    
    if (contas[idx].status == ENCERRADA) {
        printf("Erro: Nao e possivel sacar de conta encerrada.\n");
        return 0;
    }
    
    if (contas[idx].saldo < valor) {
        printf("Erro: Saldo insuficiente. Saldo atual: R$ %.2f\n", contas[idx].saldo);
        return 0;
    }
    
    contas[idx].saldo -= valor;
    printf("Saque realizado com sucesso! Novo saldo: R$ %.2f\n", contas[idx].saldo);
    return 1;
}

// Transfere valor entre contas
int transferir(Conta contas[], int qtd, int origem, int destino, double valor) {
    if (valor <= 0) {
        printf("Erro: Valor de transferencia deve ser maior que zero.\n");
        return 0;
    }
    
    int idx_origem = encontrar_conta_por_numero(contas, qtd, origem);
    if (idx_origem == -1) {
        printf("Erro: Conta de origem nao encontrada.\n");
        return 0;
    }
    
    int idx_destino = encontrar_conta_por_numero(contas, qtd, destino);
    if (idx_destino == -1) {
        printf("Erro: Conta de destino nao encontrada.\n");
        return 0;
    }
    
    if (contas[idx_origem].status == ENCERRADA) {
        printf("Erro: Conta de origem esta encerrada.\n");
        return 0;
    }
    
    if (contas[idx_destino].status == ENCERRADA) {
        printf("Erro: Conta de destino esta encerrada.\n");
        return 0;
    }
    
    if (contas[idx_origem].saldo < valor) {
        printf("Erro: Saldo insuficiente na conta de origem. Saldo: R$ %.2f\n", 
               contas[idx_origem].saldo);
        return 0;
    }
    
    contas[idx_origem].saldo -= valor;
    contas[idx_destino].saldo += valor;
    printf("Transferencia realizada com sucesso!\n");
    printf("Novo saldo conta %d: R$ %.2f\n", origem, contas[idx_origem].saldo);
    printf("Novo saldo conta %d: R$ %.2f\n", destino, contas[idx_destino].saldo);
    return 1;
}

// Atualiza telefone e agência
int atualizar_contato(Conta contas[], int qtd, int numero,
                      const char* novo_telefone, const char* nova_agencia) {
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf("Erro: Conta nao encontrada.\n");
        return 0;
    }
    
    if (novo_telefone != NULL && strlen(novo_telefone) > 0) {
        strncpy(contas[idx].telefone, novo_telefone, TAM_TELEFONE - 1);
        contas[idx].telefone[TAM_TELEFONE - 1] = '\0';
    }
    
    if (nova_agencia != NULL && strlen(nova_agencia) > 0) {
        strncpy(contas[idx].agencia, nova_agencia, TAM_AGENCIA - 1);
        contas[idx].agencia[TAM_AGENCIA - 1] = '\0';
    }
    
    printf("Dados atualizados com sucesso!\n");
    return 1;
}

// Encerra uma conta
int encerrar_conta(Conta contas[], int qtd, int numero) {
    int idx = encontrar_conta_por_numero(contas, qtd, numero);
    if (idx == -1) {
        printf("Erro: Conta nao encontrada.\n");
        return 0;
    }
    
    if (contas[idx].status == ENCERRADA) {
        printf("Erro: Conta ja esta encerrada.\n");
        return 0;
    }
    
    if (contas[idx].saldo != 0.0) {
        printf("Erro: Conta so pode ser encerrada com saldo zero. Saldo atual: R$ %.2f\n",
               contas[idx].saldo);
        return 0;
    }
    
    contas[idx].status = ENCERRADA;
    printf("Conta encerrada com sucesso!\n");
    return 1;
}

// Lista contas com filtro opcional
void listar_contas(const Conta contas[], int qtd, int filtro_status) {
    printf("\n========== LISTA DE CONTAS ==========\n");
    int encontradas = 0;
    
    for (int i = 0; i < qtd; i++) {
        // Aplica filtro: -1 = todas, ATIVA = ativas, ENCERRADA = encerradas
        if (filtro_status != -1 && contas[i].status != filtro_status) {
            continue;
        }
        
        encontradas++;
        printf("\nConta #%d\n", contas[i].numero);
        printf("  Nome: %s\n", contas[i].nome);
        printf("  CPF: %s\n", contas[i].cpf);
        printf("  Agencia: %s\n", contas[i].agencia);
        printf("  Telefone: %s\n", contas[i].telefone);
        printf("  Saldo: R$ %.2f\n", contas[i].saldo);
        printf("  Status: %s\n", contas[i].status == ATIVA ? "ATIVA" : "ENCERRADA");
        printf("-------------------------------------\n");
    }
    
    if (encontradas == 0) {
        printf("Nenhuma conta encontrada com os criterios especificados.\n");
    } else {
        printf("Total de contas listadas: %d\n", encontradas);
    }
}

// Mostra dados de uma conta específica
void mostrar_dados(const Conta* c) {
    printf("\n========== DADOS DA CONTA ==========\n");
    printf("Numero: %d\n", c->numero);
    printf("Nome: %s\n", c->nome);
    printf("CPF: %s\n", c->cpf);
    printf("Agencia: %s\n", c->agencia);
    printf("Telefone: %s\n", c->telefone);
    printf("Saldo: R$ %.2f\n", c->saldo);
    printf("Status: %s\n", c->status == ATIVA ? "ATIVA" : "ENCERRADA");
    printf("====================================\n");
}

// Função principal
int main() {
    Conta contas[MAX_CONTAS];
    int qtd_contas = 0;
    int proximo_numero = 1001;
    int opcao;
    
    printf("========================================\n");
    printf("   SISTEMA BANCARIO - GESTAO DE CONTAS\n");
    printf("========================================\n");
    
    do {
        printf("\n========== MENU PRINCIPAL ==========\n");
        printf("1. Abrir conta\n");
        printf("2. Depositar\n");
        printf("3. Sacar\n");
        printf("4. Transferir\n");
        printf("5. Consultar saldo e dados\n");
        printf("6. Atualizar telefone e agencia\n");
        printf("7. Listar contas\n");
        printf("8. Encerrar conta\n");
        printf("9. Sair\n");
        printf("====================================\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            printf("Erro: Opcao invalida.\n");
            continue;
        }
        limpar_buffer();
        
        switch (opcao) {
            case 1: {
                char nome[TAM_NOME], cpf[TAM_CPF], agencia[TAM_AGENCIA], telefone[TAM_TELEFONE];
                printf("\n--- Abrir Nova Conta ---\n");
                printf("Nome completo: ");
                fgets(nome, TAM_NOME, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                
                printf("CPF (somente numeros): ");
                fgets(cpf, TAM_CPF, stdin);
                cpf[strcspn(cpf, "\n")] = '\0';
                
                printf("Agencia: ");
                fgets(agencia, TAM_AGENCIA, stdin);
                agencia[strcspn(agencia, "\n")] = '\0';
                
                printf("Telefone: ");
                fgets(telefone, TAM_TELEFONE, stdin);
                telefone[strcspn(telefone, "\n")] = '\0';
                
                if (abrir_conta(contas, &qtd_contas, proximo_numero, nome, cpf, agencia, telefone)) {
                    proximo_numero++;
                }
                break;
            }
            
            case 2: {
                int numero;
                double valor;
                printf("\n--- Depositar ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                printf("Valor do deposito: R$ ");
                scanf("%lf", &valor);
                limpar_buffer();
                depositar(contas, qtd_contas, numero, valor);
                break;
            }
            
            case 3: {
                int numero;
                double valor;
                printf("\n--- Sacar ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                printf("Valor do saque: R$ ");
                scanf("%lf", &valor);
                limpar_buffer();
                sacar(contas, qtd_contas, numero, valor);
                break;
            }
            
            case 4: {
                int origem, destino;
                double valor;
                printf("\n--- Transferir ---\n");
                printf("Numero da conta de origem: ");
                scanf("%d", &origem);
                printf("Numero da conta de destino: ");
                scanf("%d", &destino);
                printf("Valor da transferencia: R$ ");
                scanf("%lf", &valor);
                limpar_buffer();
                transferir(contas, qtd_contas, origem, destino, valor);
                break;
            }
            
            case 5: {
                int tipo_busca, numero;
                char cpf[TAM_CPF];
                printf("\n--- Consultar Conta ---\n");
                printf("1. Buscar por numero da conta\n");
                printf("2. Buscar por CPF\n");
                printf("Escolha: ");
                scanf("%d", &tipo_busca);
                limpar_buffer();
                
                int idx = -1;
                if (tipo_busca == 1) {
                    printf("Numero da conta: ");
                    scanf("%d", &numero);
                    limpar_buffer();
                    idx = encontrar_conta_por_numero(contas, qtd_contas, numero);
                } else if (tipo_busca == 2) {
                    printf("CPF: ");
                    fgets(cpf, TAM_CPF, stdin);
                    cpf[strcspn(cpf, "\n")] = '\0';
                    idx = encontrar_conta_por_cpf(contas, qtd_contas, cpf);
                } else {
                    printf("Opcao invalida.\n");
                    break;
                }
                
                if (idx != -1) {
                    mostrar_dados(&contas[idx]);
                } else {
                    printf("Conta nao encontrada.\n");
                }
                break;
            }
            
            case 6: {
                int numero;
                char telefone[TAM_TELEFONE], agencia[TAM_AGENCIA];
                printf("\n--- Atualizar Dados ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                limpar_buffer();
                
                printf("Novo telefone (Enter para manter atual): ");
                fgets(telefone, TAM_TELEFONE, stdin);
                telefone[strcspn(telefone, "\n")] = '\0';
                
                printf("Nova agencia (Enter para manter atual): ");
                fgets(agencia, TAM_AGENCIA, stdin);
                agencia[strcspn(agencia, "\n")] = '\0';
                
                atualizar_contato(contas, qtd_contas, numero, telefone, agencia);
                break;
            }
            
            case 7: {
                int filtro;
                printf("\n--- Listar Contas ---\n");
                printf("1. Todas as contas\n");
                printf("2. Somente contas ativas\n");
                printf("3. Somente contas encerradas\n");
                printf("Escolha: ");
                scanf("%d", &filtro);
                limpar_buffer();
                
                int filtro_status = -1;
                if (filtro == 2) filtro_status = ATIVA;
                else if (filtro == 3) filtro_status = ENCERRADA;
                
                listar_contas(contas, qtd_contas, filtro_status);
                break;
            }
            
            case 8: {
                int numero;
                printf("\n--- Encerrar Conta ---\n");
                printf("Numero da conta: ");
                scanf("%d", &numero);
                limpar_buffer();
                encerrar_conta(contas, qtd_contas, numero);
                break;
            }
            
            case 9: {
                char confirmacao;
                printf("\nDeseja realmente sair? (S/N): ");
                scanf("%c", &confirmacao);
                limpar_buffer();
                if (confirmacao == 'S' || confirmacao == 's') {
                    printf("\nObrigado por usar o Sistema Bancario!\n");
                } else {
                    opcao = 0;
                }
                break;
            }
            
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
        
    } while (opcao != 9);
    
    return 0;
}