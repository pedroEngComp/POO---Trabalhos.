package utils;

import domain.Compromisso;
import java.util.Comparator;

public class ComparadorPrioridade implements Comparator<Compromisso> {

    @Override
    public int compare(Compromisso c1, Compromisso c2) {
    	int p1 = c1.getGrauPrioridade() * c1.FatorFinal();
        int p2 = c2.getGrauPrioridade() * c2.FatorFinal();
        
        if (p1 != p2) {
            return Integer.compare(p2, p1); //compara em ordem decrescentes
        }

        int dataComp = c1.getDataHoraInicio().compareTo(c2.getDataHoraInicio());
        if (dataComp != 0) {
            return dataComp;
        }

        int tipo1 = c1.getTipo().getPrioridadeDesempate();
        int tipo2 = c2.getTipo().getPrioridadeDesempate();
        
        if (tipo1 != tipo2) {
            return Integer.compare(tipo2, tipo1); 
            }
        return c1.getDescricao().compareTo(c2.getDescricao());
    }
}