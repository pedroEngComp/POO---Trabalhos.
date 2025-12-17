package enumerations;

public enum ECompromissos {

	REUNIAO(5), EVENTO(4), AULA(3), PARTICULAR(2), ORIENTACAO(1);//ordem direta do roteiro. 	
	
	private int prioridadeDesempate;

    ECompromissos(int prioridade) {
        this.prioridadeDesempate = prioridade;
    }

    public int getPrioridadeDesempate() {
        return prioridadeDesempate;
    }
}
