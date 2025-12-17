package domain;

import java.time.LocalDate;
import java.time.LocalTime;

import enumerations.ECompromissos;

public class Orientacao extends Compromisso {

	private String orientado;
	private String tipoCurso;
	private String dataDefesa;

	public Orientacao(String id, LocalDate data, LocalTime hora, int duracaoMinutos, int grauPrioridade,
			boolean adiavel, String idConflitante, String orientado, String tipoCurso, String dataDefesa) {

		super(id, data, hora, duracaoMinutos, grauPrioridade, adiavel, idConflitante);
		this.orientado = orientado;
		this.tipoCurso = tipoCurso;
		this.dataDefesa = dataDefesa;

	}

	public String getOrientado() {
		return orientado;
	}

	public void setOrientado(String orientado) {
		this.orientado = orientado;
	}

	public String getTipoCurso() {
		return tipoCurso;
	}

	public void setTipoCurso(String tipoCurso) {
		this.tipoCurso = tipoCurso;
	}

	public String getDataDefesa() {
		return dataDefesa;
	}

	public void setDataDefesa(String dataDefesa) {
		this.dataDefesa = dataDefesa;
	}

	@Override
	public ECompromissos getTipo() {
		return ECompromissos.ORIENTACAO;
	}

	@Override
	public int getFatorBase() {
		return 1;
	}

	@Override
	public String getDescricao() {
		return "Orientação de " + this.orientado;

	}

	@Override
	public String getExibicao() {
		return "Nível: " + this.tipoCurso + "\n" + "Assunto: " + this.dataDefesa;
	}

}
