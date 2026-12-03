CC = gcc
CFLAGS = -Wall -g
all: relatorio.exe

relatorio.exe: relatorio.o relatorios_pacientes.o relatorios_ocupacao.o relatorios_medicos.o relatorios_remedios.o
	$(CC) relatorio.o relatorios_pacientes.o relatorios_ocupacao.o relatorios_medicos.o relatorios_remedios.o -o relatorio

relatorio.o: relatorio.c relatorio_config.h relatorios_pacientes.h relatorios_ocupacao.h relatorios_medicos.h relatorios_remedios.h
	$(CC) $(CFLAGS) -c relatorio.c

relatorios_pacientes.o: relatorios_pacientes.c relatorios_pacientes.h relatorios_medicos.h relatorios_remedios.h
	$(CC) $(CFLAGS) -c relatorios_pacientes.c

relatorios_ocupacao.o: relatorios_ocupacao.c relatorios_ocupacao.h relatorios_pacientes.h
	$(CC) $(CFLAGS) -c relatorios_ocupacao.c

relatorios_medicos.o: relatorios_medicos.c relatorios_medicos.h
	$(CC) $(CFLAGS) -c relatorios_medicos.c

relatorios_remedios.o: relatorios_remedios.c relatorios_remedios.h
	$(CC) $(CFLAGS) -c relatorios_remedios.c

clean:
	del /Q *.o relatorio.exe relatorio