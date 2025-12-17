package domain;

import java.time.LocalDate;
import java.time.LocalTime;

import enumerations.ECompromissos;

public class Reuniao extends Compromisso {

	public String assunto;

	public Reuniao(String id, LocalDate data, LocalTime hora, int duracaoMinutos, int grauPrioridade, boolean adiavel,
			String idConflitante, String assunto) {

		super(id, data, hora, duracaoMinutos, grauPrioridade, adiavel, idConflitante);
		this.assunto = assunto;
	}

	public String getAssunto() {
		return assunto;
	}

	public void setAssunto(String assunto) {
		this.assunto = assunto;
	}

	@Override
	public ECompromissos getTipo() {
		return ECompromissos.REUNIAO;
	}

	@Override
	public int getFatorBase() {
		return 4;
	}

	@Override
	public String getDescricao() {
		return "Reuniao de Departamento";

	}

	@Override
	public String getExibicao() {
		return "Assunto: "+ this.assunto;
	}

}
