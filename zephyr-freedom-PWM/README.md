Como o código funciona
-Leitura do Sensor: Usei a biblioteca `ultrassom.h` para pegar a distância em centímetros.
- Monitor Serial: Coloquei um `printk` pra mostrar a distância no computador enquanto o carrinho anda, assim dá pra saber se ele está medindo certo.
-Movimento:
  - Se a distância for maior que 28.5cm, ele vai reto.
  - Se ele chegar na faixa entre 22cm e 28.5cm (meu alvo), ele para totalmente.
  - Se estiver muito perto (menos de 22cm), ele também para por segurança e eu deixei o código pronto pra dar ré se precisar.
  
 Erros
- Ajuste do Alvo: No começo eu tentei parar exatamente com 20cm, mas o sensor balança um pouco o valor, aí criei uma faixa entre 22 e 28.5 para ele conseguir parar sem ficar tremendo.