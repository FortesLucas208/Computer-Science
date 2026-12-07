# Criptografia em Duas Camadas (Cifra de César + Sequência Numérica)

**Integrante:** Lucas Fortes de Melo, RGM 46761977
**Repositório GitHub:** https://github.com/FortesLucas208/Computer-Science/tree/main/Algoritms

## 1. Como usar

Compilar e executar:

```
gcc -Wall -Wextra -o criptografia criptografia.c
./criptografia
```

O programa pede três entradas:

| Entrada | Regra | Se for inválida |
|---------|-------|-----------------|
| Palavra | de 1 a 15 letras, sem acentos, números ou símbolos. Maiúsculas são convertidas para minúsculas | mostra o erro e pergunta de novo |
| SHIFT | inteiro de 0 a 25 | mostra o erro e pergunta de novo |
| Sequência | 1 = PA, 2 = PG, 3 = Fibonacci, 4 = Primos | mostra o erro e pergunta de novo |

Arquivos gerados na pasta de execução:

- `log_execucao.txt`: uma linha por letra, com a letra original, o termo da sequência, o deslocamento total e a letra cifrada.
- `resultado_criptografia.txt`: palavra codificada, SHIFT, tipo de sequência e quantidade de letras.

Se algum arquivo não puder ser criado, o programa avisa e encerra com erro.

## 2. Lógica das duas camadas

Cada letra é convertida em um número (`a` = 0 ... `z` = 25) e passa por duas etapas, sempre com módulo 26 para dar a volta no alfabeto:

1. **Camada 1, Cifra de César:** a letra é deslocada por um valor fixo, o SHIFT.
2. **Camada 2, sequência numérica:** a letra da posição `i` é deslocada por mais `seq[i]`, o i-ésimo termo da sequência escolhida.

O deslocamento total da letra `i` é `SHIFT + seq[i]`, e o resultado é `(letra + SHIFT + seq[i]) mod 26`. Como o termo muda a cada posição, a mesma letra pode virar letras diferentes em posições diferentes.

Sequências (um termo por letra, começando em `i = 0`):

| Tipo | Regra | Primeiros termos |
|------|-------|------------------|
| PA | a₁ = 1, razão 2 | 1, 3, 5, 7, 9, 11... |
| PG | a₁ = 1, razão 2 | 1, 2, 4, 8, 16, 32... |
| Fibonacci | 1, 1, depois soma dos dois anteriores | 1, 1, 2, 3, 5, 8... |
| Primos | números primos em ordem | 2, 3, 5, 7, 11, 13... |

## 3. Exemplo de execução

Palavra `banana`, SHIFT 3, sequência 4 (Primos):

```
Palavra secreta (ate 15 letras, sem acentos): banana
SHIFT (Cifra de Cesar, 0 a 25): 3
Sequencia (1-PA 2-PG 3-Fibonacci 4-Primos): 4
Palavra criptografada: ggvkbq
```

`log_execucao.txt`:

```
Letra b | seq=2 | deslocamento=5 -> g
Letra a | seq=3 | deslocamento=6 -> g
Letra n | seq=5 | deslocamento=8 -> v
Letra a | seq=7 | deslocamento=10 -> k
Letra n | seq=11 | deslocamento=14 -> b
Letra a | seq=13 | deslocamento=16 -> q
```

`resultado_criptografia.txt`:

```
Palavra codificada: ggvkbq | SHIFT: 3 | Tipo: 4 | Letras: 6
```

## 4. Testes executados

### Mesma palavra e SHIFT, sequências diferentes

Palavra `banana`, SHIFT 3. Para referência, só a Cifra de César daria `edqdqd`.

| Sequência | Resultado |
|-----------|-----------|
| 1, PA | `fgvkzo` |
| 2, PG | `ffulgj` |
| 3, Fibonacci | `fesgvl` |
| 4, Primos | `ggvkbq` |

Outros casos válidos: `CESAR` com SHIFT 5 e PA vira `imcmf` (maiúsculas normalizadas).

### Casos de erro

| Entrada | Mensagem |
|---------|----------|
| palavra `cafe1` | use somente letras de A a Z |
| palavra `café` | use somente letras de A a Z |
| palavra com 16 letras | a palavra tem 16 letras, o máximo é 15 |
| palavra vazia | a palavra não pode ser vazia |
| SHIFT `30` ou `-1` | o valor deve estar entre 0 e 25 |
| SHIFT `x` | digite apenas um número inteiro |
| sequência `9` | o valor deve estar entre 1 e 4 |
| sequência `abc` | digite apenas um número inteiro |
| pasta sem permissão de escrita | não foi possível criar o arquivo (retorna erro) |

## 5. Análise e comparação das sequências

Para ver o deslocamento puro de cada sequência, cifrei 15 letras `a` com SHIFT 0. Como `a` vale 0, a saída mostra o fluxo de deslocamentos de cada sequência (módulo 26):

| Sequência | Saída para `aaaaaaaaaaaaaaa` | Comportamento |
|-----------|------------------------------|---------------|
| PA | `bdfhjlnprtvxzbd` | repete a cada 13 letras (a 14ª letra volta a ser `b`) |
| PG | `bceiqgmywskuoce` | repete a cada 12 letras a partir da 2ª (a 14ª letra volta a ser `c`) |
| Fibonacci | `bbcdfinvidloznm` | o período é 84, bem maior que 15 letras, então não repete na palavra |
| Primos | `cdfhlnrtxdflprv` | sem padrão regular de repetição |

**O que se observa:**

- Em todos os casos, letras iguais da palavra viram letras diferentes (em `banana`, os três `a` viram letras distintas). Isso esconde a análise de frequência de letras, que quebra a Cifra de César simples em segundos.
- **PA e PG** são as mais fracas. Como o módulo 26 faz o deslocamento se repetir, um texto longo teria trechos cifrados com a mesma chave, o que facilita ataques como os usados contra a cifra de Vigenère. A PA ainda cresce de forma linear e previsível.
- **Fibonacci e Primos** são mais fortes dentro do limite de 15 letras. O fluxo de deslocamentos não repete e é menos evidente de reconhecer. Os primos, por serem quase todos ímpares, tornam o deslocamento ímpar na maioria das posições, o que é um pequeno vazamento de padrão.

**Conclusão:** das quatro, Fibonacci e Primos geram a cifra mais difícil de analisar, e PA é a mais fraca. Mesmo assim, nenhuma é segura pelos padrões atuais. O algoritmo é fixo e conhecido, e há só 26 valores de SHIFT e 4 sequências, ou seja, 104 combinações. Quem souber o método testa todas em instantes. A segurança real depende de manter o método em segredo, e isso não é uma boa base. Sistemas reais usam algoritmos públicos e chaves grandes e secretas, como o AES.

## 6. Organização do código

| Função | Responsabilidade |
|--------|------------------|
| `ler_linha` | leitura segura de uma linha do teclado |
| `ler_palavra` | lê e valida a palavra, converte para minúsculas |
| `ler_inteiro_faixa` | lê um inteiro dentro de uma faixa (SHIFT e tipo de sequência) |
| `gerar_sequencia` | gera os termos da sequência escolhida |
| `ehPrimo` | verifica se um número é primo |
| `camada_cesar` | camada 1: deslocamento fixo |
| `camada_sequencia` | camada 2: deslocamento pelo termo da sequência |
| `gravar_arquivos` | grava o log e o resultado, verificando falhas de `fopen` |
