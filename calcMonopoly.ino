//Variáveis dos pinos da tela
int D1 = 8;
int D2 = 11;
int D3 = 12;
int D4 = 4;
int a = 9;
int b = 7;
int c = 2;
int d = 6;
int e = 5;
int f = 10;
int g = 3;

//Variáveis dos pinos dos botôes
int C1 = 13;
int C2 = A4;
int C3 = A5;
int R1 = A3;
int R2 = A2;
int R3 = A1;
int R4 = A0;

//Variável de leitura dos botões
int key[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
int ki;

//Variaveis de jogadores
int jog[] = { 1500, 1500, 1500, 1500 };

//Variáveis eletórias
int i;
int j;
char valor[7] = { '\0', '\0', '\0', '\0', '\0', '\0', '\0' };
int mem[4] = { 0, 0, 0, 0 };
int itempo;
int jtempo;
int al;

void setup() {
  //Definindo estado inicial dos pinos da tela
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
  pinMode(D4, OUTPUT);
  pinMode(a, OUTPUT);
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  pinMode(e, OUTPUT);
  pinMode(f, OUTPUT);
  pinMode(g, OUTPUT);
  digitalWrite(a, HIGH);
  digitalWrite(b, HIGH);
  digitalWrite(c, HIGH);
  digitalWrite(d, HIGH);
  digitalWrite(e, HIGH);
  digitalWrite(f, HIGH);
  digitalWrite(g, HIGH);
  digitalWrite(D4, LOW);
  digitalWrite(D3, LOW);
  digitalWrite(D2, LOW);
  digitalWrite(D1, LOW);

  //Definindo estado inicial dos pinos dos botôes
  pinMode(C1, OUTPUT);
  pinMode(C2, OUTPUT);
  pinMode(C3, OUTPUT);
  pinMode(R1, INPUT);
  pinMode(R2, INPUT);
  pinMode(R3, INPUT);
  pinMode(R4, INPUT);

  //Definição do serial
  Serial.begin(9600);
  tela(8888, 2000);
}

void loop() {
  verKey();
  valor[0] = '\0';
  valor[1] = '\0';
  valor[2] = '\0';
  valor[3] = '\0';
  if (key[12] == 1) {
    delay(500);

    //Adicionar 200 ao jogador
    if (key[0] == 1) {
      //Espera o numero do jogador
      key[12] = 0;
      while (not(key[12] == 1)) {
        verKey();
      }

      //Adiciona o dinheiro e mostra
      if (key[11] == 1) {
        jog[0] = jog[0] + 200;
        i = 0;
      } else if (key[10] == 1) {
        jog[1] = jog[1] + 200;
        i = 1;
      } else if (key[9] == 1) {
        jog[2] = jog[2] + 200;
        i = 2;
      } else if (key[7] == 1) {
        jog[3] = jog[3] + 200;
        i = 3;
      } else {
        i = 4;
      }

      Serial.println(jog[i]);  //Mostra o valor
      tela(jog[i], 500);
    }

    //Taxa de riqueza
    else if (key[1] == 1) {
      key[12] = 0;
      while (not(key[12] == 1)) {
        verKey();
      }
      if (key[11] == 1) {
        jog[0] = jog[0] - (jog[0] / 10);
        i = 0;
      } else if (key[10] == 1) {
        jog[1] = jog[1] - (jog[1] / 10);
        i = 1;
      } else if (key[9] == 1) {
        jog[2] = jog[2] - (jog[2] / 10);
        i = 2;
      } else if (key[7] == 1) {
        jog[3] = jog[3] - (jog[3] / 10);
        i = 3;
      } else {
        i = 4;
      }

      Serial.println(jog[i]);  //Mostra o valor
      tela(jog[i], 500);
    }

    //Adicionar dinheiro
    else if (key[4] == 1) {
      key[0] = 0;
      i = 0;

      //Digitar quantidade de dinheiro
      while (key[0] == 0) {
        key[12] = 0;
        while (key[12] == 0) {
          verKey();
        }
        if (key[11] == 1) {
          valor[i] = '1';
        } else if (key[10] == 1) {
          valor[i] = '2';
        } else if (key[9] == 1) {
          valor[i] = '3';
        } else if (key[8] == 1) {
          valor[i] = '0';
        } else if (key[7] == 1) {
          valor[i] = '4';
        } else if (key[6] == 1) {
          valor[i] = '5';
        } else if (key[5] == 1) {
          valor[i] = '6';
        } else if (key[3] == 1) {
          valor[i] = '7';
        } else if (key[2] == 1) {
          valor[i] = '8';
        } else if (key[1] == 1) {
          valor[i] = '9';
        } else if (key[4] == 1) {
          valor[i - 1] = '\0';
          i = i - 2;
        }

        i = i + 1;
        if ((i > 5)) {
          valor[i] = '\0';
          if (i == 6) {
            i = i - 1;
            valor[i] = '\0';
          }
        }
        Serial.println(valor);
        tela(atoi(valor), 300);
      }

      //Selecionar jogador
      key[12] = 0;
      while (key[12] == 0) {
        verKey();
      }
      if (key[11] == 1) {
        jog[0] = jog[0] + atoi(valor);
        i = 0;
      } else if (key[10] == 1) {
        jog[1] = jog[1] + atoi(valor);
        i = 1;
      } else if (key[9] == 1) {
        jog[2] = jog[2] + atoi(valor);
        i = 2;
      } else if (key[7] == 1) {
        jog[3] = jog[3] + atoi(valor);
        i = 3;
      } else {
        i = 4;
      }

      Serial.println(jog[i]);
      tela(jog[i], 500);
    }

    //Tirar dinheiro
    else if (key[5] == 1) {
      key[0] = 0;
      i = 0;

      //Digitar quantidade de dinheiro
      while (key[0] == 0) {
        key[12] = 0;
        while (key[12] == 0) {
          verKey();
        }
        if (key[11] == 1) {
          valor[i] = '1';
        } else if (key[10] == 1) {
          valor[i] = '2';
        } else if (key[9] == 1) {
          valor[i] = '3';
        } else if (key[8] == 1) {
          valor[i] = '0';
        } else if (key[7] == 1) {
          valor[i] = '4';
        } else if (key[6] == 1) {
          valor[i] = '5';
        } else if (key[5] == 1) {
          valor[i] = '6';
        } else if (key[3] == 1) {
          valor[i] = '7';
        } else if (key[2] == 1) {
          valor[i] = '8';
        } else if (key[1] == 1) {
          valor[i] = '9';
        } else if (key[4] == 1) {
          valor[i - 1] = '\0';
          i = i - 2;
        }

        i = i + 1;
        if ((i > 5)) {
          valor[i] = '\0';
          if (i == 6) {
            i = i - 1;
            valor[i] = '\0';
          }
        }
        Serial.println(valor);
        tela(atoi(valor), 300);
      }

      //Selecionar jogador
      key[12] = 0;
      while (key[12] == 0) {
        verKey();
      }
      if (key[11] == 1) {
        jog[0] = jog[0] - atoi(valor);
        i = 0;
      } else if (key[10] == 1) {
        jog[1] = jog[1] - atoi(valor);
        i = 1;
      } else if (key[9] == 1) {
        jog[2] = jog[2] - atoi(valor);
        i = 2;
      } else if (key[7] == 1) {
        jog[3] = jog[3] - atoi(valor);
        i = 3;
      } else {
        i = 4;
      }

      Serial.println(jog[i]);
      tela(jog[i], 500);
    }

    //Transferir dinheiro
    else if (key[8] == 1) {
      key[0] = 0;
      i = 0;

      //Digitar quantidade de dinheiro
      while (key[0] == 0) {
        key[12] = 0;
        while (key[12] == 0) {
          verKey();
        }
        if (key[11] == 1) {
          valor[i] = '1';
        } else if (key[10] == 1) {
          valor[i] = '2';
        } else if (key[9] == 1) {
          valor[i] = '3';
        } else if (key[8] == 1) {
          valor[i] = '0';
        } else if (key[7] == 1) {
          valor[i] = '4';
        } else if (key[6] == 1) {
          valor[i] = '5';
        } else if (key[5] == 1) {
          valor[i] = '6';
        } else if (key[3] == 1) {
          valor[i] = '7';
        } else if (key[2] == 1) {
          valor[i] = '8';
        } else if (key[1] == 1) {
          valor[i] = '9';
        } else if (key[4] == 1) {
          valor[i - 1] = '\0';
          i = i - 2;
        }

        i = i + 1;
        if ((i > 5)) {
          valor[i] = '\0';
          if (i == 6) {
            i = i - 1;
            valor[i] = '\0';
          }
        }
        Serial.println(atoi(valor));
        tela(atoi(valor), 300);
      }

      //Selecionar o jogador que vai dar o dinheiro
      key[12] = 0;
      while (key[12] == 0) {
        verKey();
      }
      if (key[11] == 1) {
        jog[0] = jog[0] - atoi(valor);
        j = 0;
      } else if (key[10] == 1) {
        jog[1] = jog[1] - atoi(valor);
        j = 1;
      } else if (key[9] == 1) {
        jog[2] = jog[2] - atoi(valor);
        j = 2;
      } else if (key[7] == 1) {
        jog[3] = jog[3] - atoi(valor);
        j = 3;
      } else {
        j = 4;
      }

      Serial.println(jog[j]);
      tela(jog[j], 500);

      //Selecionar o jogador que vai receber o dinheiro
      key[12] = 0;
      while (key[12] == 0) {
        verKey();
      }
      if (key[11] == 1) {
        jog[0] = jog[0] + atoi(valor);
        i = 0;
      } else if (key[10] == 1) {
        jog[1] = jog[1] + atoi(valor);
        i = 1;
      } else if (key[9] == 1) {
        jog[2] = jog[2] + atoi(valor);
        i = 2;
      } else if (key[7] == 1) {
        jog[3] = jog[3] + atoi(valor);
        i = 3;
      } else {
        i = 4;
      }

      Serial.println(jog[i]);
      tela(jog[i], 500);
    } else if (key[11] == 1) {
      Serial.println(jog[0]);
      tela(jog[0], 2000);
    } else if (key[10] == 1) {
      Serial.println(jog[1]);
      tela(jog[1], 2000);
    } else if (key[9] == 1) {
      Serial.println(jog[2]);
      tela(jog[2], 2000);
    } else if (key[7] == 1) {
      Serial.println(jog[3]);
      tela(jog[3], 2000);
    }
  }
}

int verKey() {
  //Verifica a primeria coluna
  digitalWrite(C1, HIGH);
  if (analogRead(R1) >= 1020) {
    key[0] = 1;
  } else {
    key[0] = 0;
  }
  if (analogRead(R2) >= 1020) {
    key[1] = 1;
  } else {
    key[1] = 0;
  }
  if (analogRead(R3) >= 1020) {
    key[2] = 1;
  } else {
    key[2] = 0;
  }
  if (analogRead(R4) >= 1020) {
    key[3] = 1;
  } else {
    key[3] = 0;
  }
  digitalWrite(C1, LOW);

  //Verificação da coluna 2
  digitalWrite(C2, HIGH);
  if (analogRead(R1) == 1023) {
    key[4] = 1;
  } else {
    key[4] = 0;
  }
  if (analogRead(R2) == 1023) {
    key[5] = 1;
  } else {
    key[5] = 0;
  }
  if (analogRead(R3) == 1023) {
    key[6] = 1;
  } else {
    key[6] = 0;
  }
  if (analogRead(R4) == 1023) {
    key[7] = 1;
  } else {
    key[7] = 0;
  }
  digitalWrite(C2, LOW);

  //Coluna 3
  digitalWrite(C3, HIGH);
  if (analogRead(R1) == 1023) {
    key[8] = 1;
  } else {
    key[8] = 0;
  }
  if (analogRead(R2) == 1023) {
    key[9] = 1;
  } else {
    key[9] = 0;
  }
  if (analogRead(R3) == 1023) {
    key[10] = 1;
  } else {
    key[10] = 0;
  }
  if (analogRead(R4) == 1023) {
    key[11] = 1;
  } else {
    key[11] = 0;
  }
  digitalWrite(C3, LOW);

  //Verificar se os números não são todos 0
  ki = 0;
  key[12] = 0;
  while (not(ki == 12)) {
    if (key[ki] == 1) {
      key[12] = 1;
      break;
    }
    ki = ki + 1;
  }
}

void nada() {
  digitalWrite(a, HIGH);
  digitalWrite(b, HIGH);
  digitalWrite(c, HIGH);
  digitalWrite(d, HIGH);
  digitalWrite(e, HIGH);
  digitalWrite(f, HIGH);
  digitalWrite(g, HIGH);
}

void zero() {
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, HIGH);
}

void um() {
  digitalWrite(a, HIGH);
  digitalWrite(b, HIGH);
  digitalWrite(c, HIGH);
  digitalWrite(d, HIGH);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, HIGH);
}

void dois() {
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
  digitalWrite(c, HIGH);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
  digitalWrite(f, HIGH);
  digitalWrite(g, LOW);
}

void tres() {
  digitalWrite(a, LOW);
  digitalWrite(b, HIGH);
  digitalWrite(c, HIGH);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
}

void quatro() {
  digitalWrite(a, HIGH);
  digitalWrite(b, HIGH);
  digitalWrite(c, LOW);
  digitalWrite(d, HIGH);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
}

void cinco() {
  digitalWrite(a, LOW);
  digitalWrite(b, HIGH);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
}

void seis() {
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  digitalWrite(e, HIGH);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
}

void sete() {
  digitalWrite(a, HIGH);
  digitalWrite(b, HIGH);
  digitalWrite(c, HIGH);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, HIGH);
}

void oito() {
  digitalWrite(a, LOW);
  digitalWrite(b, LOW);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
}

void nove() {
  digitalWrite(a, LOW);
  digitalWrite(b, HIGH);
  digitalWrite(c, LOW);
  digitalWrite(d, LOW);
  digitalWrite(e, LOW);
  digitalWrite(f, LOW);
  digitalWrite(g, LOW);
}

void tela(int num, int tempo) {
  al = 20;
  if (num >= 9999) {
    itempo = 0;
    while (itempo <= (tempo / 40)) {
      itempo = itempo + 1;
      nove();
      digitalWrite(D1, HIGH);
      delay(5);
      digitalWrite(D1, LOW);
      digitalWrite(D2, HIGH);
      delay(5);
      digitalWrite(D2, LOW);
      digitalWrite(D3, HIGH);
      delay(5);
      digitalWrite(D3, LOW);
      digitalWrite(D4, HIGH);
      delay(5);
      digitalWrite(D4, LOW);
    }
    num = num - 9999;
  }

  //Primeiro caractere (Da esquerda para a direita)

  if ((num < 9999) and (num > 8999)) {
    num = num - 9000;
    mem[0] = 9;
  } else if ((num <= 8999) and (num > 7999)) {
    num = num - 8000;
    mem[0] = 8;
  } else if ((num <= 7999) and (num > 6999)) {
    num = num - 7000;
    mem[0] = 7;
  } else if ((num <= 6999) and (num > 5999)) {
    num = num - 6000;
    mem[0] = 6;
  } else if ((num <= 5999) and (num > 4999)) {
    num = num - 5000;
    mem[0] = 5;
  } else if ((num <= 4999) and (num > 3999)) {
    num = num - 4000;
    mem[0] = 4;
  } else if ((num <= 3999) and (num > 2999)) {
    num = num - 3000;
    mem[0] = 3;
  } else if ((num <= 2999) and (num > 1999)) {
    num = num - 2000;
    mem[0] = 2;
  } else if ((num <= 1999) and (num > 999)) {
    num = num - 1000;
    mem[0] = 1;
  } else if (num < 1000) {
    mem[0] = 10;
    al = al - 5;
  }

  //Segundo digido da esquerda para direita
  if ((num <= 999) and (num > 899)) {
    num = num - 900;
    mem[1] = 9;
  } else if ((num <= 899) and (num > 799)) {
    num = num - 800;
    mem[1] = 8;
  } else if ((num <= 799) and (num > 699)) {
    num = num - 700;
    mem[1] = 7;
  } else if ((num <= 699) and (num > 599)) {
    num = num - 600;
    mem[1] = 6;
  } else if ((num <= 599) and (num > 499)) {
    num = num - 500;
    mem[1] = 5;
  } else if ((num <= 499) and (num > 399)) {
    num = num - 400;
    mem[1] = 4;
  } else if ((num <= 399) and (num > 299)) {
    num = num - 300;
    mem[1] = 3;
  } else if ((num <= 299) and (num > 199)) {
    num = num - 200;
    mem[1] = 2;
  } else if ((num <= 199) and (num > 99)) {
    num = num - 100;
    mem[1] = 1;
  } else if (num <= 99) {
    if (mem[0] < 10) {
      mem[1] = 0;
    } else {
      mem[1] = 10;
      al = al - 5;
    }
  }

  //Terceiro dígito da esquerda para a direita
  if ((num <= 99) and (num > 89)) {
    num = num - 90;
    mem[2] = 9;
  } else if ((num <= 89) and (num > 79)) {
    num = num - 80;
    mem[2] = 8;
  } else if ((num <= 79) and (num > 69)) {
    num = num - 70;
    mem[2] = 7;
  } else if ((num <= 69) and (num > 59)) {
    num = num - 60;
    mem[2] = 6;
  } else if ((num <= 59) and (num > 49)) {
    num = num - 50;
    mem[2] = 5;
  } else if ((num <= 49) and (num > 39)) {
    num = num - 40;
    mem[2] = 4;
  } else if ((num <= 39) and (num > 29)) {
    num = num - 30;
    mem[2] = 3;
  } else if ((num <= 29) and (num > 19)) {
    num = num - 20;
    mem[2] = 2;
  } else if ((num <= 19) and (num > 9)) {
    num = num - 10;
    mem[2] = 1;
  } else if (num <= 9) {
    if (mem[1] < 10) {
      mem[2] = 0;
    } else {
      mem[2] = 10;
      al = al - 5;
    }
  }

  //Último dígito da esquerda para a direita
  if ((num <= 9) and (num > 8)) {
    mem[3] = 9;
  } else if ((num <= 8) and (num > 7)) {
    mem[3] = 8;
  } else if ((num <= 7) and (num > 6)) {
    mem[3] = 7;
  } else if ((num <= 6) and (num > 5)) {
    mem[3] = 6;
  } else if ((num <= 5) and (num > 4)) {
    mem[3] = 5;
  } else if ((num <= 4) and (num > 3)) {
    mem[3] = 4;
  } else if ((num <= 3) and (num > 2)) {
    mem[3] = 3;
  } else if ((num <= 2) and (num > 1)) {
    mem[3] = 2;
  } else if (num == 1) {
    mem[3] = 1;
  } else {
    mem[3] = 0;
  }


  //Mostrando os dígitos
  Serial.print(mem[0]);
  Serial.print(mem[1]);
  Serial.print(mem[2]);
  Serial.print(mem[3]);
  Serial.println(' ');
  itempo = 0;
  while (itempo <= (tempo / al)) {
    itempo = itempo + 1;
    if (mem[0] < 10) {
      if (mem[0] == 9) {
        nove();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 8) {
        oito();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 7) {
        sete();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 6) {
        seis();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 5) {
        cinco();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 4) {
        quatro();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 3) {
        tres();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 2) {
        dois();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 1) {
        um();
        digitalWrite(D4, HIGH);
      } else if (mem[0] == 0) {
        zero();
        digitalWrite(D4, HIGH);
      }
      delay(5);
      digitalWrite(D4, LOW);
    }
    if (mem[1] < 10) {
      if (mem[1] == 9) {
        nove();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 8) {
        oito();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 7) {
        sete();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 6) {
        seis();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 5) {
        cinco();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 4) {
        quatro();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 3) {
        tres();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 2) {
        dois();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 1) {
        um();
        digitalWrite(D3, HIGH);
      } else if (mem[1] == 0) {
        zero();
        digitalWrite(D3, HIGH);
      }
      delay(5);
      digitalWrite(D3, LOW);
    }
    if (mem[2] < 10) {
      if (mem[2] == 9) {
        nove();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 8) {
        oito();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 7) {
        sete();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 6) {
        seis();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 5) {
        cinco();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 4) {
        quatro();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 3) {
        tres();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 2) {
        dois();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 1) {
        um();
        digitalWrite(D2, HIGH);
      } else if (mem[2] == 0) {
        zero();
        digitalWrite(D2, HIGH);
      }
      delay(5);
      digitalWrite(D2, LOW);
    }
    if (mem[3] < 10) {
      if (mem[3] == 9) {
        nove();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 8) {
        oito();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 7) {
        sete();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 6) {
        seis();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 5) {
        cinco();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 4) {
        quatro();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 3) {
        tres();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 2) {
        dois();
        digitalWrite(D1, HIGH);
      } else if (mem[3] == 1) {
        um();
        digitalWrite(D1, HIGH);
      } else {
        zero();
        digitalWrite(D1, HIGH);
      }
      delay(5);
      digitalWrite(D1, LOW);
    }
  }
}