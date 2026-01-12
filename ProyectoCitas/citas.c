#include <stdio.h>
#include <string.h>
#include "citas.h"

/* ===== FUNCIONES DE VALIDACION ===== */

int validarHora(char hora[]) {
	int h, m;
	if (sscanf(hora, "%d:%d", &h, &m) != 2) {
		return 0;
	}
	if (h < 0 || h > 23 || m < 0 || m > 59) {
		return 0;
	}
	return 1;
}

int validarFecha(char fecha[]) {
	int d, m, a;
	if (sscanf(fecha, "%d/%d/%d", &d, &m, &a) != 3) {
		return 0;
	}
	if (d < 1 || d > 31 || m < 1 || m > 12 || a < 2024) {
		return 0;
	}
	return 1;
}

/* ===== VERIFICAR DISPONIBILIDAD ===== */

int medicoDisponible(int codigoMedico, char fecha[], char hora[]) {
	FILE *archivo = fopen("citas.txt", "r");
	
	if (archivo == NULL) {
		return 1;
	}
	
	Cita cita;
	
	while (fscanf(archivo, "%d|%19[^|]|%d|%19[^|]|%9[^|]|%14[^\n]\n", &cita.id, cita.cedula, &cita.codigoMedico, cita.fecha, cita.hora, cita.estado) == 6) {
		
		if (cita.codigoMedico == codigoMedico &&
			strcmp(cita.fecha, fecha) == 0 &&
			strcmp(cita.hora, hora) == 0 &&
			strcmp(cita.estado, "ACTIVA") == 0) {
			
			fclose(archivo);
			return 0;
		}
	}
	
	fclose(archivo);
	return 1;
}

/* ===== ASIGNAR CITA ===== */

void asignarCita() {
	Cita cita;
	
	printf("\n=== ASIGNAR CITA ===\n");
	
	printf("ID de la cita: ");
	scanf("%d", &cita.id);
	getchar();
	
	printf("Cedula del paciente: ");
	fgets(cita.cedula, 20, stdin);
	cita.cedula[strcspn(cita.cedula, "\n")] = 0;
	
	if (strlen(cita.cedula) == 0) {
		printf("La cedula no puede estar vacia.\n");
		return;
	}
	
	printf("Codigo del medico: ");
	scanf("%d", &cita.codigoMedico);
	getchar();
	
	printf("Fecha (dd/mm/aaaa): ");
	fgets(cita.fecha, 20, stdin);
	cita.fecha[strcspn(cita.fecha, "\n")] = 0;
	
	if (!validarFecha(cita.fecha)) {
		printf("Formato de fecha incorrecto.\n");
		return;
	}
	
	printf("Hora (hh:mm): ");
	fgets(cita.hora, 10, stdin);
	cita.hora[strcspn(cita.hora, "\n")] = 0;
	
	if (!validarHora(cita.hora)) {
		printf("Formato de hora incorrecto.\n");
		return;
	}
	
	if (!medicoDisponible(cita.codigoMedico, cita.fecha, cita.hora)) {
		printf("El medico no esta disponible en ese horario.\n");
		return;
	}
	
	strcpy(cita.estado, "ACTIVA");
	
	FILE *archivo = fopen("citas.txt", "a");
	
	if (archivo == NULL) {
		printf("No se pudo abrir el archivo de citas.\n");
		return;
	}
	
	fprintf(archivo, "%d|%s|%d|%s|%s|%s\n", cita.id, cita.cedula, cita.codigoMedico, cita.fecha, cita.hora, cita.estado);
	
	fclose(archivo);
	
	printf("Cita asignada correctamente.\n");
}

void listarTodasLasCitas() {
	FILE *archivo = fopen("citas.txt", "r");
	
	if (archivo == NULL) {
		printf("No hay citas registradas.\n");
		return;
	}
	
	Cita cita;
	
	printf("\n=== LISTA DE TODAS LAS CITAS ===\n");
	
	while (fscanf(archivo, "%d|%[^|]|%d|%[^|]|%[^|]|%[^\n]\n",
				  &cita.id,
				  cita.cedula,
				  &cita.codigoMedico,
				  cita.fecha,
				  cita.hora,
				  cita.estado) == 6) {
		
		printf("ID Cita: %d\n", cita.id);
		printf("Cedula Paciente: %s\n", cita.cedula);
		printf("Codigo Medico: %d\n", cita.codigoMedico);
		printf("Fecha: %s\n", cita.fecha);
		printf("Hora: %s\n", cita.hora);
		printf("Estado: %s\n", cita.estado);
		printf("----------------------------\n");
	}
	
	fclose(archivo);
}

void listarCitasPorPaciente(char cedula[]) {
	FILE *archivo = fopen("citas.txt", "r");
	
	if (archivo == NULL) {
		printf("No hay citas registradas.\n");
		return;
	}
	
	Cita cita;
	int encontrado = 0;
	
	printf("\n=== MIS CITAS ===\n");
	
	while (fscanf(archivo, "%d|%[^|]|%d|%[^|]|%[^|]|%[^\n]\n",
				  &cita.id,
				  cita.cedula,
				  &cita.codigoMedico,
				  cita.fecha,
				  cita.hora,
				  cita.estado) == 6) {
		
		if (strcmp(cita.cedula, cedula) == 0) {
			encontrado = 1;
			printf("ID Cita: %d\n", cita.id);
			printf("Codigo Medico: %d\n", cita.codigoMedico);
			printf("Fecha: %s\n", cita.fecha);
			printf("Hora: %s\n", cita.hora);
			printf("Estado: %s\n", cita.estado);
			printf("----------------------------\n");
		}
	}
	
	if (!encontrado) {
		printf("No tiene citas registradas.\n");
	}
	
	fclose(archivo);
}

void listarYGestionarCitasMedico(int codigoMedico) {
	FILE *archivo = fopen("citas.txt", "r");
	FILE *temporal;
	Cita cita;
	int hayCitas = 0;
	
	if (archivo == NULL) {
		printf("No existen citas registradas.\n");
		return;
	}
	
	printf("\n=== CITAS DEL MEDICO ===\n");
	
	while (fscanf(archivo,
				  "%d|%[^|]|%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
				  &cita.id,
				  cita.cedula,
				  &cita.codigoMedico,
				  cita.fecha,
				  cita.hora,
				  cita.estado,
				  cita.diagnostico,
				  cita.cuadroClinico,
				  cita.tratamiento) == 9) {
		
		if (cita.codigoMedico == codigoMedico) {
			hayCitas = 1;
			
			printf("\nID Cita: %d\n", cita.id);
			printf("Cedula Paciente: %s\n", cita.cedula);
			printf("Fecha: %s\n", cita.fecha);
			printf("Hora: %s\n", cita.hora);
			printf("Estado: %s\n", cita.estado);
			printf("Diagnostico: %s\n", cita.diagnostico);
			printf("Cuadro Clinico: %s\n", cita.cuadroClinico);
			printf("Tratamiento: %s\n", cita.tratamiento);
			printf("---------------------------\n");
		}
	}
	
	fclose(archivo);
	
	if (!hayCitas) {
		printf("No tiene citas asignadas.\n");
		return;
	}
	
	int opcion;
	printf("\n¿Desea cambiar el estado de alguna cita?\n");
	printf("1. Si\n");
	printf("2. No\n");
	printf("Seleccione una opcion: ");
	scanf("%d", &opcion);
	fflush(stdin);
	
	if (opcion != 1) {
		return;
	}
	
	int idBuscar;
	printf("Ingrese el ID de la cita: ");
	scanf("%d", &idBuscar);
	fflush(stdin);
	
	archivo = fopen("citas.txt", "r");
	temporal = fopen("temp.txt", "w");
	
	if (archivo == NULL || temporal == NULL) {
		printf("Error al procesar archivos.\n");
		return;
	}
	
	int encontrada = 0;
	int opcionEstado;
	
	printf("\nSeleccione el nuevo estado:\n");
	printf("1. No asistio\n");
	printf("2. Cancelada\n");
	printf("3. Reprogramada\n");
	printf("Opcion: ");
	scanf("%d", &opcionEstado);
	fflush(stdin);
	
	while (fscanf(archivo,
				  "%d|%[^|]|%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
				  &cita.id,
				  cita.cedula,
				  &cita.codigoMedico,
				  cita.fecha,
				  cita.hora,
				  cita.estado,
				  cita.diagnostico,
				  cita.cuadroClinico,
				  cita.tratamiento) == 9) {
		
		if (cita.id == idBuscar && cita.codigoMedico == codigoMedico) {
			encontrada = 1;
			
			if (opcionEstado == 1) {
				strcpy(cita.estado, "No asistio");
			} else if (opcionEstado == 2) {
				strcpy(cita.estado, "Cancelada");
			} else if (opcionEstado == 3) {
				printf("Nueva fecha: ");
				fgets(cita.fecha, 20, stdin);
				cita.fecha[strcspn(cita.fecha, "\n")] = 0;
				
				printf("Nueva hora: ");
				fgets(cita.hora, 20, stdin);
				cita.hora[strcspn(cita.hora, "\n")] = 0;
				
				strcpy(cita.estado, "Reprogramada");
			}
		}
		
		fprintf(temporal,
				"%d|%s|%d|%s|%s|%s|%s|%s|%s\n",
				cita.id,
				cita.cedula,
				cita.codigoMedico,
				cita.fecha,
				cita.hora,
				cita.estado,
				cita.diagnostico,
				cita.cuadroClinico,
				cita.tratamiento);
	}
	
	fclose(archivo);
	fclose(temporal);
	
	remove("citas.txt");
	rename("temp.txt", "citas.txt");
	
	if (encontrada) {
		printf("Estado de la cita actualizado correctamente.\n");
	} else {
		printf("No se encontro la cita o no pertenece a este medico.\n");
	}
}

void menuPaciente() {
	FILE *archivo, *temporal;
	Cita cita;
	char cedulaPaciente[20];
	int opcion;
	int hayCitas = 0;
	
	printf("\nIngrese su cedula: ");
	fgets(cedulaPaciente, 20, stdin);
	cedulaPaciente[strcspn(cedulaPaciente, "\n")] = 0;
	
	do {
		printf("\n=== MENU PACIENTE ===\n");
		printf("1. Listar mis citas\n");
		printf("2. Cancelar una cita\n");
		printf("3. Reprogramar una cita\n");
		printf("4. Salir\n");
		printf("Seleccione una opcion: ");
		scanf("%d", &opcion);
		fflush(stdin);
		
		if (opcion == 1) {
			archivo = fopen("citas.txt", "r");
			
			if (archivo == NULL) {
				printf("No existen citas registradas.\n");
				continue;
			}
			
			hayCitas = 0;
			printf("\n=== MIS CITAS ===\n");
			
			while (fscanf(archivo,
						  "%d|%[^|]|%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
						  &cita.id,
						  cita.cedula,
						  &cita.codigoMedico,
						  cita.fecha,
						  cita.hora,
						  cita.estado,
						  cita.diagnostico,
						  cita.cuadroClinico,
						  cita.tratamiento) == 9) {
				
				if (strcmp(cita.cedula, cedulaPaciente) == 0) {
					hayCitas = 1;
					
					printf("\nID: %d\n", cita.id);
					printf("Fecha: %s\n", cita.fecha);
					printf("Hora: %s\n", cita.hora);
					printf("Estado: %s\n", cita.estado);
					printf("----------------------\n");
				}
			}
			
			fclose(archivo);
			
			if (!hayCitas) {
				printf("No tiene citas registradas.\n");
			}
		}
		
		else if (opcion == 2 || opcion == 3) {
			int idBuscar;
			int encontrada = 0;
			
			archivo = fopen("citas.txt", "r");
			temporal = fopen("temp.txt", "w");
			
			if (archivo == NULL || temporal == NULL) {
				printf("Error al abrir archivos.\n");
				continue;
			}
			
			printf("Ingrese el ID de la cita: ");
			scanf("%d", &idBuscar);
			fflush(stdin);
			
			while (fscanf(archivo,
						  "%d|%[^|]|%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]\n",
						  &cita.id,
						  cita.cedula,
						  &cita.codigoMedico,
						  cita.fecha,
						  cita.hora,
						  cita.estado,
						  cita.diagnostico,
						  cita.cuadroClinico,
						  cita.tratamiento) == 9) {
				
				if (cita.id == idBuscar &&
					strcmp(cita.cedula, cedulaPaciente) == 0) {
					
					encontrada = 1;
					
					if (opcion == 2) {
						strcpy(cita.estado, "Cancelada");
					} else {
						printf("Nueva fecha: ");
						fgets(cita.fecha, 20, stdin);
						cita.fecha[strcspn(cita.fecha, "\n")] = 0;
						
						printf("Nueva hora: ");
						fgets(cita.hora, 20, stdin);
						cita.hora[strcspn(cita.hora, "\n")] = 0;
						
						strcpy(cita.estado, "Reprogramada");
					}
				}
				
				fprintf(temporal,
						"%d|%s|%d|%s|%s|%s|%s|%s|%s\n",
						cita.id,
						cita.cedula,
						cita.codigoMedico,
						cita.fecha,
						cita.hora,
						cita.estado,
						cita.diagnostico,
						cita.cuadroClinico,
						cita.tratamiento);
			}
			
			fclose(archivo);
			fclose(temporal);
			
			remove("citas.txt");
			rename("temp.txt", "citas.txt");
			
			if (encontrada)
				printf("Operacion realizada correctamente.\n");
			else
				printf("No se encontro la cita o no le pertenece.\n");
		}
		
	} while (opcion != 4);
}
