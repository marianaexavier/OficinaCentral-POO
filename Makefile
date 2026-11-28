# Makefile fino: so chama o CMake (R4)
BUILD := build

.PHONY: all roda verifica limpa

# make: configura e compila
all:
	cmake -S . -B $(BUILD)
	cmake --build $(BUILD)

# make roda: compila e executa a demonstracao
roda: all
	./$(BUILD)/demo

# make verifica: compila com -Werror (portao), roda e confere que a ultima linha e vivos=0
verifica: all
	@test "$$(./$(BUILD)/demo | tail -n 1)" = "vivos=0" \
		&& echo "VERIFICA OK: portao passou e vivos=0" \
		|| { echo "VERIFICA FALHOU: ultima linha diferente de vivos=0"; exit 1; }

# make limpa: apaga a pasta de compilacao
limpa:
	rm -rf $(BUILD)