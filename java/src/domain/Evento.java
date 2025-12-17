package domain;

import java.time.LocalDate;
import java.time.LocalTime;

import enumerations.ECompromissos;

public class Evento extends Compromisso {

	private String evento;
	private String local;

	public Evento(String id, LocalDate data, LocalTime hora, int duracaoMinutos, int grauPrioridade, boolean adiavel,
			String idConflitante, String evento, String local) {

		super(id, data, hora, (duracaoMinutos * 24 * 60), grauPrioridade, adiavel, idConflitante);// fiz a conversão
																									// direta dos dias
																									// para minutos no
																									// construtor.

		this.evento = evento;
		this.local = local;
	}

	public String getEvento() {
		return evento;
	}

	public void setEvento(String evento) {
		this.evento = evento;
	}

	public String getLocal() {
		return local;
	}

	public void setLocal(String local) {
		this.local = local;
	}

	@Override
	public ECompromissos getTipo() {
		return ECompromissos.EVENTO;
	}

	@Override
	public int getFatorBase() {
		return 3;
	}

	@Override
	public String getDescricao() {
		return this.evento;
	}
	@Override
	protected boolean inadiavel() {
		return true;
	}

	@Override
	public String getExibicao() {
		return "Local: " + this.local;
	}

}
