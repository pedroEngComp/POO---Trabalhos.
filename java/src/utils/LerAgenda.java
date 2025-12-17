package utils;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.time.LocalDate;
import java.time.LocalTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;

import java.util.List;

import domain.Aula;
import domain.Compromisso;
import domain.Evento;
import domain.Orientacao;
import domain.Particular;
import domain.Reuniao;

public class LerAgenda {

	private static final DateTimeFormatter DATE = DateTimeFormatter.ofPattern("dd/MM/yyyy");
	private static final DateTimeFormatter TIME = DateTimeFormatter.ofPattern("HH:mm");

	public List<Compromisso> lerArquivo(String caminhoArquivo) {

		List<Compromisso> lista = new ArrayList<>();

		try (BufferedReader br = new BufferedReader(new FileReader(caminhoArquivo))) {
			String linha;
			while ((linha = br.readLine()) != null) {
				if (linha.trim().isEmpty())
					continue;

				char tipo = linha.charAt(0);
				String id = linha.substring(1).trim();

				Compromisso novo = null;
				switch (tipo) {
				case 'A':
					novo = lerAula(br, id);
					break;
				case 'E':
					novo = lerEvento(br, id);
					break;
				case 'R':
					novo = lerReuniao(br, id);
					break;
				case 'P':
					novo = lerParticular(br, id);
					break;
				case 'O':
					novo = lerOrientacao(br, id);
					break;
				}

				if (novo != null) {
					lista.add(novo);
				}
			}
		} catch (IOException e) {
			e.printStackTrace();
		}
		return lista;
	}

	private Compromisso lerOrientacao(BufferedReader br, String id) throws IOException {

		String linhaDataHora = br.readLine();// le a linha normalmente
		String[] partesDataHora = linhaDataHora.split(" ");// ao encontrar espaço, divie em um vetor de string [0,1].
		LocalDate data = LocalDate.parse(partesDataHora[0], DATE);// parte[0] = data como no exemplo.
		LocalTime hora = LocalTime.parse(partesDataHora[1], TIME);// parte[1] = hora.
		int duracao = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio
		boolean adiavel = Boolean.parseBoolean(br.readLine().trim());
		String orientado = br.readLine().trim();// le o String em linha e finaliza quando vazio
		String tipoCurso = br.readLine().trim();// le o String em linha e finaliza quando vazio
		String dataDefesa = br.readLine().trim();
		int prioridade = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio

		return new Orientacao(id, data, hora, duracao, prioridade, adiavel, null, orientado, tipoCurso, dataDefesa);
	}

	private Compromisso lerParticular(BufferedReader br, String id) throws IOException {

		String linhaDataHora = br.readLine();// le a linha normalmente
		String[] partesDataHora = linhaDataHora.split(" ");// ao encontrar espaço, divie em um vetor de string [0,1].
		LocalDate data = LocalDate.parse(partesDataHora[0], DATE);// parte[0] = data como no exemplo.
		LocalTime hora = LocalTime.parse(partesDataHora[1], TIME);// parte[1] = hora.
		int duracao = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio
		boolean adiavel = Boolean.parseBoolean(br.readLine().trim());
		String motivo = br.readLine().trim();// le o String em linha e finaliza quando vazio
		String local = br.readLine().trim();// le o String em linha e finaliza quando vazio
		int prioridade = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio

		return new Particular(id, data, hora, duracao, prioridade, adiavel, null, motivo, local);
	}

	private Compromisso lerReuniao(BufferedReader br, String id) throws IOException {
		String linhaDataHora = br.readLine();// le a linha normalmente
		String[] partesDataHora = linhaDataHora.split(" ");// ao encontrar espaço, divie em um vetor de string [0,1].
		LocalDate data = LocalDate.parse(partesDataHora[0], DATE);// parte[0] = data como no exemplo.
		LocalTime hora = LocalTime.parse(partesDataHora[1], TIME);// parte[1] = hora.
		int duracao = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio
		boolean adiavel = Boolean.parseBoolean(br.readLine().trim());
		String motivo = br.readLine().trim();// le o String em linha e finaliza quando vazio
		int prioridade = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio

		return new Reuniao(id, data, hora, duracao, prioridade, adiavel, null, motivo);
	}

	private Compromisso lerEvento(BufferedReader br, String id) throws IOException {

		String linhaDataHora = br.readLine();// le a linha normalmente
		String[] partesDataHora = linhaDataHora.split(" ");// ao encontrar espaço, divie em um vetor de string [0,1].
		LocalDate data = LocalDate.parse(partesDataHora[0], DATE);// parte[0] = data como no exemplo.
		LocalTime hora = LocalTime.parse(partesDataHora[1], TIME);// parte[1] = hora.
		int duracao = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio
		String evento = br.readLine().trim();// le o String em linha e finaliza quando vazio
		String local = br.readLine().trim();// le o String em linha e finaliza quando vazio
		int prioridade = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio

		return new Evento(id, data, hora, duracao, prioridade, false, null, evento, local);
	}

	private Aula lerAula(BufferedReader br, String id) throws IOException {

		String linhaDataHora = br.readLine();// le a linha normalmente
		String[] partesDataHora = linhaDataHora.split(" ");// ao encontrar espaço, divie em um vetor de string [0,1].
		LocalDate data = LocalDate.parse(partesDataHora[0], DATE);// parte[0] = data como no exemplo.
		LocalTime hora = LocalTime.parse(partesDataHora[1], TIME);// parte[1] = hora.
		int duracao = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio
		String disciplina = br.readLine().trim();// le o String em linha e finaliza quando vazio
		String tipoCurso = br.readLine().trim();// le o String em linha e finaliza quando vazio
		int prioridade = Integer.parseInt(br.readLine().trim());// le os inteiros da linha e finaliza quando vazio

		return new Aula(id, data, hora, duracao, prioridade, false, null, disciplina, tipoCurso); // arquivos finais.
	}
}
