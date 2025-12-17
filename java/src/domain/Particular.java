package domain;

import java.time.LocalDate;
import java.time.LocalTime;

import enumerations.ECompromissos;

public class Particular extends Compromisso {

	private String motivo;
	private String local;

	public Particular(String id, LocalDate data, LocalTime hora, int duracaoMinutos, int grauPrioridade,
			boolean adiavel, String idConflitante, String motivo, String local) {
		super(id, data, hora, duracaoMinutos, grauPrioridade, adiavel, idConflitante);

		this.motivo = motivo;
		this.local = local;
	}

	public String getMotivo() {
		return motivo;
	}

	public void setMotivo(String motivo) {
		this.motivo = motivo;
	}

	public String getLocal() {
		return local;
	}

	public void setLocal(String local) {
		this.local = local;
	}

	@Override
	public ECompromissos getTipo() {
		return ECompromissos.PARTICULAR;
	}

	@Override
	public int getFatorBase() {
		return 2;
	}

	@Override
	public String getDescricao() {
		return this.motivo;

	}

	@Override
	public String getExibicao() {
		return "Local: " + this.local;
	}

}
