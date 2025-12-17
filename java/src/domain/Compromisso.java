package domain;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.time.LocalTime;

import enumerations.ECompromissos;

public abstract class Compromisso {

	private String id;
	private LocalDate data;
	private LocalTime hora;
	private int duracaoMinutos;
	private int grauPrioridade;
	private boolean adiavel;

	private String idConflitante;

	public Compromisso(String id, LocalDate data, LocalTime hora, int duracaoMinutos, int grauPrioridade,
			boolean adiavel, String idConflitante) {
		super();
		this.id = id;
		this.data = data;
		this.hora = hora;
		this.duracaoMinutos = duracaoMinutos;
		this.grauPrioridade = grauPrioridade;
		this.adiavel = adiavel;
		this.idConflitante = idConflitante;
	}

	public String getId() {
		return id;
	}

	public void setId(String id) {
		this.id = id;
	}

	public LocalDate getData() {
		return data;
	}

	public void setData(LocalDate data) {
		this.data = data;
	}

	public LocalTime getHora() {
		return hora;
	}

	public void setHora(LocalTime hora) {
		this.hora = hora;
	}

	public int getDuracaoMinutos() {
		return duracaoMinutos;
	}

	public void setDuracaoMinutos(int duracaoMinutos) {
		this.duracaoMinutos = duracaoMinutos;
	}

	public int getGrauPrioridade() {
		return grauPrioridade;
	}

	public void setGrauPrioridade(int grauPrioridade) {
		this.grauPrioridade = grauPrioridade;
	}

	public boolean isAdiavel() {
		return adiavel;
	}

	public void setAdiavel(boolean adiavel) {
		this.adiavel = adiavel;
	}

	public String getIdConflitante() {
		return idConflitante;
	}

	public void setIdConflitante(String idConflitante) {
		this.idConflitante = idConflitante;
	}

	public abstract ECompromissos getTipo();

	public abstract int getFatorBase();

	public abstract String getDescricao();
	
	public abstract String getExibicao();

	public int FatorFinal() {

		int Fator = getFatorBase();

		if (!this.adiavel && !inadiavel()) {
			Fator += 1;
		}
		return Fator;
	}

	protected boolean inadiavel() {
		return false;// polimorfismo por sobreescrita em aulas e eventos, com true.
	}

	public LocalDateTime getDataHoraInicio() {
		return LocalDateTime.of(this.data, this.hora);
	}

	public LocalDateTime getDataHoraFim() {
		return getDataHoraInicio().plusMinutes(this.duracaoMinutos);
	}

	public int compara(Compromisso outro) {
		return this.getDataHoraInicio().compareTo(outro.getDataHoraInicio());
	}

}
