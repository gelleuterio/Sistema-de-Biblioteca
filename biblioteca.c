#include <stdio.h>

int main() {
    int quantidadeLivro = 0, quantidadeLeitor = 0, quantidadeEmprestimo = 0;
    int menu, opcao, codigoProcurado, encontrado;
    int proximoLivro = 100, proximoLeitor = 200, proximoEmprestimo = 1000;
    int livrosDisponiveis = 0, livrosEmprestados = 0;
    FILE *arquivo;

    struct livro {
        int codigo, ano, quantidade, disponiveis;
        char titulo[100], autor[100];
    };

    struct leitor {
        int codigo;
        char nome[100], contato[30];
    };

    struct emprestimo {
        int codigo, codigoLivro, codigoLeitor, situacao;
        char dataEmprestimo[11], dataDevolucao[11];
    };

    struct livro livros[100];
    struct leitor leitores[100];
    struct emprestimo emprestimos[500];

    arquivo = fopen("biblioteca.dat", "rb");
    if (arquivo != NULL) {
        fread(&quantidadeLivro, sizeof(int), 1, arquivo);
        if (quantidadeLivro >= 0 && quantidadeLivro <= 100)
            fread(livros, sizeof(struct livro), quantidadeLivro, arquivo);
        else quantidadeLivro = 0;

        fread(&quantidadeLeitor, sizeof(int), 1, arquivo);
        if (quantidadeLeitor >= 0 && quantidadeLeitor <= 100)
            fread(leitores, sizeof(struct leitor), quantidadeLeitor, arquivo);
        else quantidadeLeitor = 0;

        fread(&quantidadeEmprestimo, sizeof(int), 1, arquivo);
        if (quantidadeEmprestimo >= 0 && quantidadeEmprestimo <= 500)
            fread(emprestimos, sizeof(struct emprestimo), quantidadeEmprestimo, arquivo);
        else quantidadeEmprestimo = 0;
        fclose(arquivo);

        if (quantidadeLivro > 0) proximoLivro = livros[quantidadeLivro - 1].codigo + 1;
        if (quantidadeLeitor > 0) proximoLeitor = leitores[quantidadeLeitor - 1].codigo + 1;
        if (quantidadeEmprestimo > 0) proximoEmprestimo = emprestimos[quantidadeEmprestimo - 1].codigo + 1;
        printf("Dados carregados com sucesso!\n");
    }

    do {
        printf("\n================================================\n");
        printf("                 BIBLIOTECA\n");
        printf("================================================\n");
        printf("| CÓDIGO |              SERVIÇO                |\n");
        printf("------------------------------------------------\n");
        printf("|    1   |               Livros                |\n");
        printf("|    2   |              Leitores               |\n");
        printf("|    3   |             Empréstimos             |\n");
        printf("|    4   |              Relatórios             |\n");
        printf("|    0   |             Salvar e sair            |\n");
        printf("================================================\n");
        printf("Selecione uma opção: ");
        scanf("%d", &menu);

        switch (menu) {
            case 1:
                do {
                    printf("\n==============================================\n");
                    printf("                    LIVROS\n");
                    printf("==============================================\n");
                    printf("| 1 | Cadastrar livro                         |\n");
                    printf("| 2 | Listar livros                           |\n");
                    printf("| 3 | Pesquisar livro                         |\n");
                    printf("| 4 | Editar livro                            |\n");
                    printf("| 5 | Excluir livro                           |\n");
                    printf("| 0 | Voltar                                  |\n");
                    printf("==============================================\n");
                    printf("Selecione uma opção: ");
                    scanf("%d", &opcao);

                    switch (opcao) {
                        case 1:
                            if (quantidadeLivro < 100) {
                                printf("\n========== CADASTRAR LIVRO ==========\n");
                                printf("Título: ");
                                scanf(" %99[^\n]", livros[quantidadeLivro].titulo);
                                printf("Autor: ");
                                scanf(" %99[^\n]", livros[quantidadeLivro].autor);
                                printf("Ano de publicação: ");
                                scanf("%d", &livros[quantidadeLivro].ano);
                                printf("Quantidade de exemplares: ");
                                scanf("%d", &livros[quantidadeLivro].quantidade);

                                encontrado = 0;
                                for (int i = 0; i < quantidadeLivro; i++) {
                                    if (livros[i].codigo == proximoLivro) encontrado = 1;
                                }

                                if (livros[quantidadeLivro].titulo[0] != '\0' &&
                                    livros[quantidadeLivro].autor[0] != '\0' &&
                                    livros[quantidadeLivro].ano > 0 &&
                                    livros[quantidadeLivro].quantidade > 0 && !encontrado) {
                                    livros[quantidadeLivro].codigo = proximoLivro;
                                    livros[quantidadeLivro].disponiveis = livros[quantidadeLivro].quantidade;
                                    printf("Livro cadastrado com sucesso! Código: %d\n", proximoLivro);
                                    quantidadeLivro++;
                                    proximoLivro++;
                                } else {
                                    printf("Dados inválidos. Cadastro não realizado.\n");
                                }
                            } else printf("Limite de livros atingido!\n");
                            break;

                        case 2:
                            if (quantidadeLivro > 0) {
                                printf("\n========== ACERVO DE LIVROS ==========\n");
                                for (int i = 0; i < quantidadeLivro; i++) {
                                    printf("--------------------------------------\n");
                                    printf("Código: %d\n", livros[i].codigo);
                                    printf("Título: %s\n", livros[i].titulo);
                                    printf("Autor: %s\n", livros[i].autor);
                                    printf("Ano: %d\n", livros[i].ano);
                                    printf("Quantidade: %d\n", livros[i].quantidade);
                                    printf("Disponíveis: %d\n", livros[i].disponiveis);
                                }
                            } else printf("Ainda não há livros cadastrados.\n");
                            break;

                        case 3: {
                            int tipoPesquisa;
                            char tituloProcurado[100];

                            printf("Como deseja pesquisar?\n");
                            printf("1 - Código\n");
                            printf("2 - Título\n");
                            printf("Selecione uma opção: ");
                            scanf("%d", &tipoPesquisa);

                            encontrado = 0;

                            if (tipoPesquisa == 1) {
                                printf("Digite o código do livro: ");
                                scanf("%d", &codigoProcurado);

                                for (int i = 0; i < quantidadeLivro; i++) {
                                    if (livros[i].codigo == codigoProcurado) {
                                        printf("Código: %d | Título: %s | Autor: %s\n", livros[i].codigo, livros[i].titulo, livros[i].autor);
                                        printf("Ano: %d | Disponíveis: %d de %d\n", livros[i].ano, livros[i].disponiveis, livros[i].quantidade);
                                        encontrado = 1;
                                        break;
                                    }
                                }
                            } else if (tipoPesquisa == 2) {
                                printf("Digite o título do livro: ");
                                scanf(" %99[^\n]", tituloProcurado);

                                for (int i = 0; i < quantidadeLivro; i++) {
                                    int iguais = 1;
                                    int j = 0;

                                    while (tituloProcurado[j] != '\0' || livros[i].titulo[j] != '\0') {
                                        if (tituloProcurado[j] != livros[i].titulo[j]) {
                                            iguais = 0;
                                            break;
                                        }
                                        j++;
                                    }

                                    if (iguais) {
                                        printf("Código: %d | Título: %s | Autor: %s\n", livros[i].codigo, livros[i].titulo, livros[i].autor);
                                        printf("Ano: %d | Disponíveis: %d de %d\n", livros[i].ano, livros[i].disponiveis, livros[i].quantidade);
                                        encontrado = 1;
                                    }
                                }
                            } else {
                                printf("Opção inválida!\n");
                                break;
                            }

                            if (!encontrado) printf("Livro não encontrado.\n");
                            break;
                        }

                        case 4: {
                            printf("Digite o código do livro: ");
                            scanf("%d", &codigoProcurado);
                            encontrado = 0;
                            for (int i = 0; i < quantidadeLivro; i++) {
                                if (livros[i].codigo == codigoProcurado) {
                                    encontrado = 1;
                                    printf("1 - Título\n2 - Autor\n3 - Ano\n4 - Quantidade\n");
                                    printf("O que deseja alterar? ");
                                    scanf("%d", &menu);
                                    switch (menu) {
                                        case 1:
                                            printf("Novo título: ");
                                            scanf(" %99[^\n]", livros[i].titulo);
                                            break;
                                        case 2:
                                            printf("Novo autor: ");
                                            scanf(" %99[^\n]", livros[i].autor);
                                            break;
                                        case 3:
                                            printf("Novo ano: ");
                                            scanf("%d", &livros[i].ano);
                                            break;
                                        case 4: {
                                            int emprestados = livros[i].quantidade - livros[i].disponiveis;
                                            printf("Nova quantidade total: ");
                                            scanf("%d", &livros[i].quantidade);
                                            if (livros[i].quantidade >= emprestados)
                                                livros[i].disponiveis = livros[i].quantidade - emprestados;
                                            else {
                                                livros[i].quantidade = emprestados;
                                                printf("Quantidade não pode ser menor que os exemplares emprestados.\n");
                                            }
                                            break;
                                        }
                                        default:
                                            printf("Opção inválida!\n");
                                    }
                                    if (menu >= 1 && menu <= 4) printf("Livro atualizado!\n");
                                    break;
                                }
                            }
                            if (!encontrado) printf("Livro não encontrado.\n");
                            break;
                        }

                        case 5: {
                            printf("Digite o código do livro: ");
                            scanf("%d", &codigoProcurado);
                            encontrado = 0;
                            for (int i = 0; i < quantidadeLivro; i++) {
                                if (livros[i].codigo == codigoProcurado) {
                                    encontrado = 1;
                                    int emprestimoAtivo = 0;
                                    for (int j = 0; j < quantidadeEmprestimo; j++) {
                                        if (emprestimos[j].codigoLivro == codigoProcurado && emprestimos[j].situacao == 1)
                                            emprestimoAtivo = 1;
                                    }
                                    if (emprestimoAtivo) printf("Não é possível excluir: existe empréstimo ativo.\n");
                                    else {
                                        for (int j = i; j < quantidadeLivro - 1; j++) livros[j] = livros[j + 1];
                                        quantidadeLivro--;
                                        printf("Livro excluído com sucesso!\n");
                                    }
                                    break;
                                }
                            }
                            if (!encontrado) printf("Livro não encontrado.\n");
                            break;
                        }
                        case 0: break;
                        default: printf("Opção inválida!\n");
                    }
                } while (opcao != 0);
                break;

            case 2:
                do {
                    printf("\n==============================================\n");
                    printf("                   LEITORES\n");
                    printf("==============================================\n");
                    printf("| 1 | Cadastrar leitor                        |\n");
                    printf("| 2 | Listar leitores                         |\n");
                    printf("| 0 | Voltar                                  |\n");
                    printf("==============================================\n");
                    printf("Selecione uma opção: ");
                    scanf("%d", &opcao);
                    switch (opcao) {
                        case 1:
                            if (quantidadeLeitor < 100) {
                                printf("Nome: ");
                                scanf(" %99[^\n]", leitores[quantidadeLeitor].nome);
                                printf("Contato: ");
                                scanf(" %29[^\n]", leitores[quantidadeLeitor].contato);
                                encontrado = 0;
                                for (int i = 0; i < quantidadeLeitor; i++) {
                                    if (leitores[i].codigo == proximoLeitor) encontrado = 1;
                                }
                                if (leitores[quantidadeLeitor].nome[0] != '\0' && leitores[quantidadeLeitor].contato[0] != '\0' && !encontrado) {
                                    leitores[quantidadeLeitor].codigo = proximoLeitor;
                                    printf("Leitor cadastrado! Código: %d\n", proximoLeitor);
                                    quantidadeLeitor++;
                                    proximoLeitor++;
                                } else printf("Dados inválidos. Cadastro não realizado.\n");
                            } else printf("Limite de leitores atingido!\n");
                            break;
                        case 2:
                            if (quantidadeLeitor > 0) {
                                for (int i = 0; i < quantidadeLeitor; i++) {
                                    printf("Código: %d | Nome: %s | Contato: %s\n", leitores[i].codigo, leitores[i].nome, leitores[i].contato);
                                }
                            } else printf("Ainda não há leitores cadastrados.\n");
                            break;
                        case 0: break;
                        default: printf("Opção inválida!\n");
                    }
                } while (opcao != 0);
                break;

            case 3:
                do {
                    printf("\n==============================================\n");
                    printf("                 EMPRÉSTIMOS\n");
                    printf("==============================================\n");
                    printf("| 1 | Realizar empréstimo                     |\n");
                    printf("| 2 | Listar empréstimos ativos               |\n");
                    printf("| 3 | Registrar devolução                     |\n");
                    printf("| 0 | Voltar                                  |\n");
                    printf("==============================================\n");
                    printf("Selecione uma opção: ");
                    scanf("%d", &opcao);
                    switch (opcao) {
                        case 1: {
                            int indiceLivro = -1, indiceLeitor = -1;
                            if (quantidadeEmprestimo < 500) {
                                printf("Código do livro: ");
                                scanf("%d", &codigoProcurado);
                                for (int i = 0; i < quantidadeLivro; i++)
                                    if (livros[i].codigo == codigoProcurado) indiceLivro = i;
                                printf("Código do leitor: ");
                                scanf("%d", &codigoProcurado);
                                for (int i = 0; i < quantidadeLeitor; i++)
                                    if (leitores[i].codigo == codigoProcurado) indiceLeitor = i;

                                if (indiceLivro == -1) printf("Livro não encontrado.\n");
                                else if (indiceLeitor == -1) printf("Leitor não encontrado.\n");
                                else if (livros[indiceLivro].disponiveis <= 0) printf("Empréstimo não permitido: livro indisponível.\n");
                                else {
                                    emprestimos[quantidadeEmprestimo].codigo = proximoEmprestimo;
                                    emprestimos[quantidadeEmprestimo].codigoLivro = livros[indiceLivro].codigo;
                                    emprestimos[quantidadeEmprestimo].codigoLeitor = leitores[indiceLeitor].codigo;
                                    emprestimos[quantidadeEmprestimo].situacao = 1;
                                    printf("Data do empréstimo (DD/MM/AAAA): ");
                                    scanf("%10s", emprestimos[quantidadeEmprestimo].dataEmprestimo);
                                    emprestimos[quantidadeEmprestimo].dataDevolucao[0] = '\0';
                                    livros[indiceLivro].disponiveis--;
                                    printf("Empréstimo realizado! Código: %d\n", proximoEmprestimo);
                                    quantidadeEmprestimo++;
                                    proximoEmprestimo++;
                                }
                            } else printf("Limite de empréstimos atingido!\n");
                            break;
                        }
                        case 2:
                            encontrado = 0;
                            for (int i = 0; i < quantidadeEmprestimo; i++) {
                                if (emprestimos[i].situacao == 1) {
                                    printf("Código: %d | Livro: %d | Leitor: %d | Data: %s\n", emprestimos[i].codigo, emprestimos[i].codigoLivro, emprestimos[i].codigoLeitor, emprestimos[i].dataEmprestimo);
                                    encontrado = 1;
                                }
                            }
                            if (!encontrado) printf("Não há empréstimos ativos.\n");
                            break;
                        case 3: {
                            int indiceEmprestimo = -1, indiceLivro = -1;
                            printf("Código do empréstimo: ");
                            scanf("%d", &codigoProcurado);
                            for (int i = 0; i < quantidadeEmprestimo; i++)
                                if (emprestimos[i].codigo == codigoProcurado) indiceEmprestimo = i;
                            if (indiceEmprestimo == -1) printf("Empréstimo não encontrado.\n");
                            else if (emprestimos[indiceEmprestimo].situacao == 0) printf("Este empréstimo já foi devolvido. Devolução duplicada não permitida.\n");
                            else {
                                for (int i = 0; i < quantidadeLivro; i++)
                                    if (livros[i].codigo == emprestimos[indiceEmprestimo].codigoLivro) indiceLivro = i;
                                if (indiceLivro != -1) {
                                    printf("Data da devolução (DD/MM/AAAA): ");
                                    scanf("%10s", emprestimos[indiceEmprestimo].dataDevolucao);
                                    emprestimos[indiceEmprestimo].situacao = 0;
                                    livros[indiceLivro].disponiveis++;
                                    printf("Devolução registrada com sucesso!\n");
                                } else printf("Livro relacionado não encontrado.\n");
                            }
                            break;
                        }
                        case 0: break;
                        default: printf("Opção inválida!\n");
                    }
                } while (opcao != 0);
                break;

            case 4:
                livrosDisponiveis = 0;
                livrosEmprestados = 0;
                for (int i = 0; i < quantidadeLivro; i++) {
                    livrosDisponiveis += livros[i].disponiveis;
                    livrosEmprestados += livros[i].quantidade - livros[i].disponiveis;
                }
                printf("\n========== RELATÓRIO DA BIBLIOTECA ==========\n");
                printf("Livros cadastrados: %d\n", quantidadeLivro);
                printf("Leitores cadastrados: %d\n", quantidadeLeitor);
                printf("Empréstimos registrados: %d\n", quantidadeEmprestimo);
                printf("Exemplares disponíveis: %d\n", livrosDisponiveis);
                printf("Exemplares emprestados: %d\n", livrosEmprestados);
                printf("Empréstimos ativos: ");
                encontrado = 0;
                for (int i = 0; i < quantidadeEmprestimo; i++)
                    if (emprestimos[i].situacao == 1) encontrado++;
                printf("%d\n", encontrado);
                break;

            case 0:
                arquivo = fopen("biblioteca.dat", "wb");
                if (arquivo == NULL) {
                    printf("Erro ao salvar os dados!\n");
                    menu = 1;
                } else {
                    fwrite(&quantidadeLivro, sizeof(int), 1, arquivo);
                    fwrite(livros, sizeof(struct livro), quantidadeLivro, arquivo);
                    fwrite(&quantidadeLeitor, sizeof(int), 1, arquivo);
                    fwrite(leitores, sizeof(struct leitor), quantidadeLeitor, arquivo);
                    fwrite(&quantidadeEmprestimo, sizeof(int), 1, arquivo);
                    fwrite(emprestimos, sizeof(struct emprestimo), quantidadeEmprestimo, arquivo);
                    fclose(arquivo);
                    printf("Dados salvos com sucesso!\n");
                    printf("Encerrando o Sistema de Biblioteca...\n");
                }
                break;

            default:
                printf("Opção inválida!\n");
        }
    } while (menu != 0);

    return 0;
}
