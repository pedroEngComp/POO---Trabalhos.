package utils;

import java.io.BufferedWriter;
import java.io.FileWriter;
import java.io.IOException;
import java.time.format.DateTimeFormatter;
import java.util.List;
import domain.Compromisso;

public class GeraRelatorios {

	private static final DateTimeFormatter DATE = DateTimeFormatter.ofPattern("dd/MM/yyyy");
	private static final DateTimeFormatter TIME = DateTimeFormatter.ofPattern("HH:mm");

	public void gerarRelatorioConfirmados(List<Compromisso> lista, String nomeArquivo) {
		lista.sort((c1, c2) -> c1.getDataHoraInicio().compareTo(c2.getDataHoraInicio()));

		try (BufferedWriter escritor = new BufferedWriter(new FileWriter(nomeArquivo))) {
			for (int i = 0; i < lista.size(); i++) {
				Compromisso c = lista.get(i);
				escritor.write(String.format("%s %s %s %s", c.getDataHoraInicio().format(DATE),
						c.getDataHoraInicio().format(TIME), c.getId(), c.getDescricao()));

				escritor.newLine();
				if (i < lista.size() - 1)
					escritor.newLine();
			}
		} catch (IOException e) {
			e.printStackTrace();
		}
	}

	public void gerarRelatorioAdiados(List<Compromisso> lista, String nomeArquivo) {
		lista.sort((c1, c2) -> Integer.compare(c2.FatorFinal(), c1.FatorFinal()));

		escreverRelatorioConflito(lista, nomeArquivo);
	}

	public void gerarRelatorioCancelados(List<Compromisso> lista, String nomeArquivo) {
		lista.sort((c1, c2) -> Integer.compare(c1.getDuracaoMinutos(), c2.getDuracaoMinutos()));

		escreverRelatorioConflito(lista, nomeArquivo);
	}

	private void escreverRelatorioConflito(List<Compromisso> lista, String nomeArquivo) {
		try (BufferedWriter writer = new BufferedWriter(new FileWriter(nomeArquivo))) {
			for (int i = 0; i < lista.size(); i++) {
				Compromisso c = lista.get(i);
				writer.write(c.getId());
				writer.newLine();
				writer.write(c.getDescricao());
				writer.newLine();
				writer.write(String.valueOf(c.FatorFinal()*c.getGrauPrioridade()));
				writer.newLine();
				writer.write(c.getIdConflitante() != null ? c.getIdConflitante() : "N/A");

				writer.newLine();
				if (i < lista.size() - 1)
					writer.newLine();
			}
		} catch (IOException e) {
			e.printStackTrace();
		}
	}

	public void gerarRelatorioCompleto(List<Compromisso> lista, String nomeArquivo) {
		lista.sort((c1, c2) -> c1.getId().compareTo(c2.getId()));

		try (BufferedWriter writer = new BufferedWriter(new FileWriter(nomeArquivo))) {
			for (int i = 0; i < lista.size(); i++) {
				Compromisso c = lista.get(i);
				writer.write(c.getId() + ": " + c.getDescricao());
				writer.newLine();

				writer.write(
						"Início: " + c.getDataHoraInicio().format(DATE) + " " + c.getDataHoraInicio().format(TIME));
				writer.newLine();

				writer.write("Fim: " + c.getDataHoraFim().format(DATE) + " " + c.getDataHoraFim().format(TIME));
				writer.newLine();

				writer.write("Prioridade: " + c.FatorFinal()*c.getGrauPrioridade());
				writer.newLine();
				
				writer.write(c.getExibicao());
				writer.newLine();

				if (i < lista.size() - 1)
					writer.newLine();
			}
		} catch (IOException e) {
			e.printStackTrace();
		}
	}
}