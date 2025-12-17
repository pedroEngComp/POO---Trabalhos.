package domain;

import java.time.LocalDate;
import java.time.LocalTime;

import enumerations.ECompromissos;

public class Aula extends Compromisso {

	public String disciplina;
	public String tipoCurso;

	public Aula(String id, LocalDate data, LocalTime hora, int duracaoMinutos, int grauPrioridade, boolean adiavel,
			String idConflitante, String disciplina, String tipoCurso) {

		super(id, data, hora, duracaoMinutos, grauPrioridade, adiavel, idConflitante);

		this.disciplina = disciplina;
		this.tipoCurso = tipoCurso;
	}

	public String getDisciplina() {
		return disciplina;
	}

	public void setDisciplina(String disciplina) {
		this.disciplina = disciplina;
	}

	public String getTipoCurso() {
		return tipoCurso;
	}

	public void setTipoCurso(String tipoCurso) {
		this.tipoCurso = tipoCurso;
	}

	@Override
	public ECompromissos getTipo() {
		return ECompromissos.AULA;
	}

	@Override
	public int getFatorBase() {
		return 2;
	}

	@Override
	public String getDescricao() {
		return "Aula de " + this.disciplina;
	}

	@Override
	protected boolean inadiavel() {
		return true;
	}

	@Override
	public String getExibicao() {
		// TODO Auto-generated method stub
		return "Nível: " + this.getTipoCurso();
	}
}
