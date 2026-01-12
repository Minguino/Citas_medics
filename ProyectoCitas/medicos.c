#include <stdio.h>
#include <string.h>
#include "medicos.h"

void mostrarEspecialidades() {
	printf("\nSeleccione la especialidad:\n");
	printf("1. Medicina General\n");
	printf("2. Pediatria\n");
	printf("3. Cardiologia\n");
	printf("4. Dermatologia\n");
}

int codigoRepetido(int codigo) {
	FILE *archivo = fopen("medicos.txt", "r");
	
	if (archivo == NULL) {
		return 0;
	}
	
	Medico medico;
	
	while (fscanf(archivo,
				  "%d|%[^|]|%[^|]|%[^|]|%[^\n]\n",
				  &medico.codigo,
				  medico.nombre,
				  medico.especialidad,
				  medico.horaInicio,
				  medico.horaFin) == 5) {
		if (medico.codigo == codigo) {
			fclose(archivo);
			return 1;
		}
	}
	
	fclose(archivo);
	return 0;
}

void registrarMedico() {
	Medico medico;
	
	printf("\n=== Registrar Medico ===\n");
	
	printf("Codigo: ");
	scanf("%d", &medico.codigo);
	fflush(stdin);
	
	if (codigoRepetido(medico.codigo)) {
		printf("El codigo ya esta registrado.\n");
		return;
	}
	
	printf("Nombre: ");
	fgets(medico.nombre, 50, stdin);
	medico.nombre[strcspn(medico.nombre, "\n")] = 0;
	
	int opcionEspecialidad;
	
	mostrarEspecialidades();
	printf("Opcion: ");
	scanf("%d", &opcionEspecialidad);
	fflush(stdin);
	
	switch (opcionEspecialidad) {
	case 1: strcpy(medico.especialidad, "Medicina General"); break;
	case 2: strcpy(medico.especialidad, "Pediatria"); break;
	case 3: strcpy(medico.especialidad, "Cardiologia"); break;
	case 4: strcpy(medico.especialidad, "Dermatologia"); break;
	default:
		printf("Opcion invalida.\n");
		return;
	}
	
	printf("Dia de atencion: ");
	fgets(medico.dia, 15, stdin);
	medico.dia[strcspn(medico.dia, "\n")] = 0;
	
	printf("Hora de inicio (hh:mm): ");
	fgets(medico.horaInicio, 10, stdin);
	medico.horaInicio[strcspn(medico.horaInicio, "\n")] = 0;
	
	printf("Hora de fin (hh:mm): ");
	fgets(medico.horaFin, 10, stdin);
	medico.horaFin[strcspn(medico.horaFin, "\n")] = 0;
	
	FILE *archivo = fopen("medicos.txt", "a");
	
	if (archivo == NULL) {
		printf("No se pudo abrir el archivo.\n");
		return;
	}
	
	fprintf(archivo, "%d|%s|%s|%s|%s|%s\n", medico.codigo, medico.nombre, medico.especialidad, medico.dia, medico.horaInicio, medico.horaFin);
	
	fclose(archivo);
	
	printf("Medico registrado correctamente.\n");
}

void listarMedicos() {
	FILE *archivo = fopen("medicos.txt", "r");
	Medico medico;
	
	if (archivo == NULL) {
		printf("No hay medicos registrados.\n");
		return;
	}
	
	printf("\n=== Lista de Medicos ===\n");
	
	while (fscanf(archivo,
				  "%d|%[^|]|%[^|]|%[^|]|%[^\n]\n",
				  &medico.codigo,
				  medico.nombre,
				  medico.especialidad,
				  medico.horaInicio,
				  medico.horaFin) == 5) {
		printf("\nCodigo: %d\n", medico.codigo);
		printf("Nombre: %s\n", medico.nombre);
		printf("Especialidad: %s\n", medico.especialidad);
		printf("Dia de atencion: %s\n", medico.dia);
		printf("Horario: %s - %s\n", medico.horaInicio, medico.horaFin);
		printf("--------------------------\n");
	}
	
	fclose(archivo);
}
