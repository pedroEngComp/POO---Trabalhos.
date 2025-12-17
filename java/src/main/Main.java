package main;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

import domain.Compromisso;
import utils.GeraRelatorios;
import utils.LerAgenda;
import utils.ComparadorPrioridade;

public class Main {

	public static void main(String[] args) {
		LerAgenda leitor = new LerAgenda();
		GeraRelatorios gerador = new GeraRelatorios();

		List<Compromisso> todos = leitor.lerArquivo("agenda.txt");

		List<Compromisso> listaCompleta = new ArrayList<>(todos);

		Collections.sort(todos, new ComparadorPrioridade());

		List<Compromisso> confirmados = new ArrayList<>();
		List<Compromisso> adiados = new ArrayList<>();
		List<Compromisso> cancelados = new ArrayList<>();

		for (Compromisso atual : todos) {
			boolean conflito = false;

			for (Compromisso confirmado : confirmados) {
				if (temConflito(atual, confirmado)) {
					conflito = true;
					atual.setIdConflitante(confirmado.getId());

					if (atual.isAdiavel()) {
						adiados.add(atual);
					} else {
						cancelados.add(atual);
					}
					break;
				}
			}

			if (!conflito) {
				confirmados.add(atual);
			}
		}
		//execução dos sorts
		confirmados.sort((c1, c2) -> c1.getDataHoraInicio().compareTo(c2.getDataHoraInicio()));

		adiados.sort((c1, c2) -> Integer.compare(c2.getGrauPrioridade() * c2.FatorFinal(),
				c1.getGrauPrioridade() * c1.FatorFinal()));

		cancelados.sort((c1, c2) -> Integer.compare(c1.getDuracaoMinutos(), c2.getDuracaoMinutos()));

		listaCompleta.sort((c1, c2) -> c1.getId().compareTo(c2.getId()));
		//saida dos relatorios
		gerador.gerarRelatorioConfirmados(confirmados, "relatconfirmados.txt");
		gerador.gerarRelatorioAdiados(adiados, "relatadiados.txt");
		gerador.gerarRelatorioCancelados(cancelados, "relatcancelados.txt");
		gerador.gerarRelatorioCompleto(listaCompleta, "relatcompromissos.txt");

		gerarArquivoResultado(confirmados, adiados, cancelados, listaCompleta);
		
		//debug print
		System.out.println("Processamento concluído com sucesso!");
	}
	//testes sobre conflito
	private static boolean temConflito(Compromisso c1, Compromisso c2) {
		// (Inicio1 < Fim2) e (Inicio2 < Fim1)
		return c1.getDataHoraInicio().isBefore(c2.getDataHoraFim())
				&& c2.getDataHoraInicio().isBefore(c1.getDataHoraFim());
	}

	private static void gerarArquivoResultado(List<Compromisso> conf, List<Compromisso> adi, List<Compromisso> canc,
			List<Compromisso> comp) {
		try (BufferedReader br = new BufferedReader(new FileReader("posicoes.txt"));
				FileWriter fw = new FileWriter("resultado.txt")) {

			int i = Integer.parseInt(br.readLine().trim());
			int j = Integer.parseInt(br.readLine().trim());
			int k = Integer.parseInt(br.readLine().trim());
			int m = Integer.parseInt(br.readLine().trim());

			long soma = 0;

			if (i <= conf.size())
				soma += conf.get(i - 1).getDuracaoMinutos();
			if (j <= adi.size())
				soma += adi.get(j - 1).getDuracaoMinutos();
			if (k <= canc.size())
				soma += canc.get(k - 1).getDuracaoMinutos();
			if (m <= comp.size())
				soma += comp.get(m - 1).getDuracaoMinutos();

			fw.write(String.valueOf(soma));
			//tratamento de erros:
		} catch (IOException e) {
			System.err.println("Erro ao processar resultado.txt: " + e.getMessage());
		} catch (NumberFormatException e) {
			System.err.println("Erro no formato de posicoes.txt");
		}
	}
}