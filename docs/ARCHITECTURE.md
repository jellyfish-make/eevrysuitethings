# Architettura

## Principi

- elaborazione sulla CPU;
- buffer contigui e riutilizzabili;
- moduli separati e sperimenti isolati;
- comandi indipendenti dall'interfaccia;
- output deterministico;
- test e benchmark per ogni operazione importante.

## Prototipo YUV

- formato YUV420p non compresso;
- larghezza e altezza devono essere pari;
- `engine` espone le operazioni su sequenze in memoria;
- `sequence_io` implementa cut e concat su file con un buffer di un frame;
- la CLI usa `sequence_io`, quindi non carica l'intero file in memoria;
- la destinazione in memoria deve essere zero-inizializzata e liberata con `yuv_sequence_free`;
- input e output non possono coincidere.
