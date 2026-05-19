#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

// Variáveis globais
char professor[50], disciplina[50], turma[10];
int opcao;
char resp;
int matTemp;

struct Aluno {
	char nome[50];
	int matricula;
	float notas[3];
	struct Aluno *pProx;
};

struct Aluno inicio, *pAux, *pAnt;

void cabecalho();

void menu();
void inserir();
void exibir();
void remover();

void listarAlunos();
int contarLinhas(char *arquivo);

void salvarAluno(struct Aluno *aluno);
struct Aluno lerAlunos();

void cabecalho() {
	printf("\nPrograma Gerenciador de Matrículas com Lista Simplesmente Encadeada\n");
}

void menu(){
	system("clear");
	printf("\n\t\t===== Menu =====\n");
	printf("\n\t1 - Exibir");
	printf("\n\t2 - Diário");
	printf("\n\t3 - Inserir");
	printf("\n\t4 - Remover");
	printf("\n\t5 - Relatório");
	printf("\n\t0 - Sair");

	printf("\n\nEscolha: ");
	scanf("%d", &opcao);
	getchar();
}

void diario(){
	system("clear");
	printf("\n\t=== Dados do cabeçalho do diário ===\n");
	printf("\nProfessor: ");
	fgets(professor, 50, stdin);
	professor[strcspn(professor, "\n")] = '\0';

	printf("Disciplina: ");
	fgets(disciplina, 50, stdin);
	disciplina[strcspn(disciplina, "\n")] = '\0';

	printf("Turma: ");
	fgets(turma, 10, stdin);
	turma[strcspn(turma, "\n")] = '\0';

	printf("\nInformações registradas!\n> ");
	getchar();
}

void exibir(){
	system("clear");
	
	pAux = inicio.pProx;
	
	printf("\n\t\t===== Diário =====\n");
	printf("\n* Professor: %s ", professor);
	printf("- Disciplina: %s ", disciplina);
	printf("- Turma: %s", turma);
	printf("\n\n\t\t==================\n");

	// enquanto pAux nao for nulo
	while(pAux) {
		printf("\n* Nome: %s ", pAux->nome);
		printf("- Matrícula: %d", pAux->matricula);
		printf("\n-> Nota 1: %.1f | Nota 2: %.1f | Média: %.1f\n", 
				pAux->notas[0], pAux->notas[1], pAux->notas[2]);
		
		// passa para o proximo item na lista
		pAux = pAux->pProx;
	}
	
	printf("\n\t\t================\n");

	printf("\nPressione Enter para continuar...\n>");
	getchar();

}

void inserir(){
	pAux = &inicio;
	while(pAux->pProx)
		pAux = pAux->pProx;

	do {
		char temp[11];
		system("clear");
		printf("\n\t\t===== Cadastro de Aluno =====\n");
		pAux->pProx = (struct Aluno *) malloc(sizeof(struct Aluno));
		pAux = pAux->pProx;

		printf("\nNome: ");
		fgets(pAux->nome, 50, stdin);
		pAux->nome[strcspn(pAux->nome, "\n")] = '\0';

		printf("Matrícula: ");
		fgets(temp, 11, stdin);
		pAux->matricula = atoi(temp);

		printf("Nota 1: ");
		fgets(temp, 10, stdin);
		pAux->notas[0] = atof(temp);

		printf("Nota 2: ");
		fgets(temp, 10, stdin);
		pAux->notas[1] = atof(temp);
		
		// calculo da media
		pAux->notas[2] = (pAux->notas[0] + pAux->notas[1]) / 2;

		pAux->pProx = NULL;
		salvarAluno(pAux);

		printf("\nContinuar cadastrando? Sim [S] Não [N] \n> ");
		scanf("%c", &resp);
		getchar();

	} while(resp == 'S' || resp == 's');
	
	free(pAux);
}	

void remover() {
	
	printf("\n\t\t===== Remover Aluno =====\n");
	listarAlunos();

	printf("\nMatricula: ");
	scanf("%d", &matTemp);
	getchar();

	pAux = &inicio;
	
	while(pAux->matricula != matTemp && pAux->pProx != NULL) {
		// anterior recebe auxiliar
		pAnt = pAux;
		// auxiliar recebe proxima
		pAux = pAux->pProx;

	}
	
	if(pAux->matricula == matTemp) {
		printf("\n\nRemover %s? Sim [S] Não[N] \n> ", pAux->nome);
		scanf("%s", &resp);
		
		if(resp == 'S' || resp == 's'){
			// prox de ant -> aux
			pAnt->pProx = pAux->pProx;
			// prox de aux -> null
			pAux->pProx = NULL;
			// pAnt -> NULL
			pAnt = NULL;

			free(pAux);
		}

	} else {
		printf("\nMatrícula inexistente!");
		getchar();

		pAnt = NULL;
		pAux = NULL;

	}

}

void listarAlunos () {
	pAux = inicio.pProx;
	
	while(pAux) {
		printf("\n* Nome: %s ", pAux->nome);
		printf("- Matrícula: %d", pAux->matricula);
	
		pAux = pAux->pProx;
	}
	
	printf("\n\n\t\t=========================\n");

}

void salvarAluno(struct Aluno *aluno){
	FILE *f = fopen("alunos.txt", "a");
	
	fprintf(f, "%s|%d|%.1f|%.1f|%.1f\n", 
			aluno->nome, aluno->matricula, aluno->notas[0], aluno->notas[1], aluno->notas[2]);
	
	fclose(f);
}

void relatorioAluno (){
	int matricula = 0;
	
	printf("===== Relatorio =====\n");
	printf("Matrícula: ");
	scanf("%d", &matricula);

	FILE *f = fopen("relatorio-individual.txt", "w");

	if (f == NULL) {
		printf("relatorioAluno: erro na abertura de arquivo");
		return;
	}

	pAux = &inicio;
	
	while(pAux->matricula != matricula && pAux->pProx != NULL) {
		// anterior recebe auxiliar
		pAnt = pAux;
		// auxiliar recebe proxima
		pAux = pAux->pProx;

	}
	
	if(pAux->matricula == matricula) {
				
		fprintf(f, "===== Relatório Individual =====\n");
		fprintf(f, "Aluno: %s", pAux->nome);
	
	} else {
		printf("\nMatrícula inexistente!");
		getchar();

		pAnt = NULL;
		pAux = NULL;

	}

	fclose(f);

}



int contarLinhas(char *arquivo) {
	FILE *f = fopen(arquivo, "r");
	
	if(f == NULL){
		printf("contarLinhas - erro na abertura de arquivo");
		return 0;
	}
	
	char c;
	int linhas;

	while(!feof(f)) {
		c = fgetc(f);
		if (c == '\n') linhas++;
	}

	fclose(f);

	return linhas;
}


void main(){
	setlocale(LC_ALL, "Portuguese");

	inicio.pProx = NULL;
	cabecalho();

	do{
		do{
			menu();

			if(opcao < 0 || opcao > 5){
				opcao = -1;
				printf("\nOpcao inválida!!\n");
			}
		} while(opcao == -1);

		switch(opcao){
			case 0:
				printf("\nSaindo...\n");
				break;
			case 1:
				exibir();
				break;
			case 2:
				diario();
				break;		
			case 3:
				inserir();
				break;
			case 4:
				remover();
				break;
			case 5: 
				relatorioAluno();
				break;
			default:
				printf("\nOpcao inválida");
				getchar();
		}
	} while(opcao != 0);
}
