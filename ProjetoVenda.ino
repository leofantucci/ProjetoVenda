#include <Arduino.h>
#include <vector>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

struct Botao {
  int codigo; //Preenchido pelo tamanho do vetor
  String nome;
  int bounds[4]; //bounds[0] = x; bounds[1] = y; bounds[2] = width; bounds[3] = height; 
  bool selecionado;
};

struct Produto {
  int codigo; //Preenchido pelo tamanho do vetor
  String nome;
  double preco;
  int quantidadeEstoque;
  int quantidadeCarrinho;
};

struct Carrinho {
  std::vector<Produto> produtosCarrinho;
  double precoTotal;
};

#define BTN_ESQ 16
#define BTN_OK 17
#define BTN_DIR 21

#define FRAME_DELAY 100  // tempo entre frames em ms
#define TOTAL_FRAMES 10  // número de frames no array
#define WIDTH 320
#define HEIGHT 240

std::vector<Botao> botoes;
std::vector<Produto> produtos;
Carrinho carrinhoPrincipal;

int qtdBotoes;
int qtdProdutos;

int qtdCarrinho = 0;
int precoCarrinho = 0;
 
int seletor = 0;
int *ptrSeletor = &seletor;
int pagina = 99;
int *ptrPagina = &pagina;

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setSwapBytes(true);

  pinMode(BTN_ESQ, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  pinMode(BTN_DIR, INPUT_PULLUP);

  criarBotao("<", 0, 0, 40, 30, false); // < - 0
  criarBotao(">", 280, 0, 40, 30, false); // > - 1
  criarBotao("Adicionar", 160, 130, 100, 30, false); // Adicionar - 2
  criarBotao("🗑️", 168, 130, 50, 30, false); // Remover - 3
  criarBotao("Seguir p/ Carrinho", 160, 155, 150, 30, false); // Carrinho - 4 

  criarProduto("Produto Teste", 420.69, 22);
  criarProduto("Outro Produto", 69.69, 11);

  mostrarPagina(pagina);
}

void loop() {
  if(digitalRead(BTN_ESQ) == LOW){
    while(digitalRead(BTN_ESQ) == LOW){
      delay(100);
    }
  }

  if(digitalRead(BTN_OK) == LOW){
    clicouNoOk();
    while(digitalRead(BTN_OK) == LOW){
      delay(100);
    }
  }

  if(digitalRead(BTN_DIR) == LOW){
    
    while(digitalRead(BTN_DIR) == LOW){
      delay(100);
    }
  }
}

void moverSeletor(char key){
  switch(key){
    case 'E':
      if(seletor == 0){
        seletor = qtdBotoes-1;
      } else {
        seletor--;
      }
      break;

    case 'D':
      if(seletor == qtdBotoes-1){
        seletor = 0;
      } else{
        seletor++;
      }
      break;
  }
}

void clicouNoOk(){
  if(seletor == 0){ // <
    if(pagina == 0){
      pagina = produtos.size()-1;
    } else{
      pagina--;
    }
  }
  
  if(seletor == 1){ // > 
    if(pagina == produtos.size()-1){
      pagina = 0;
    } else{
      pagina++;
    }
  }

  if(seletor == 2){
    qtdCarrinho += 1;
  }

  if(seletor == 3){

  }
}

double calcularPrecoCarrinho(){
  double ret = 0;
  for(int i = 0; i < carrinhoPrincipal.produtosCarrinho.size(); i++){
    ret += carrinhoPrincipal.produtosCarrinho[i].quantidadeCarrinho * carrinhoPrincipal.produtosCarrinho[i].preco;
  }
  return ret;
}

void adicionarAoCarrinho(){
  Produto novoProduto;
  int encontrado = 0;
  novoProduto = produtos[pagina];
  for (auto &p : carrinhoPrincipal.produtosCarrinho) {
    if (p.codigo == novoProduto.codigo) {
      encontrado = 1;
      break;
    }
  }
  if(!encontrado){
      carrinhoPrincipal.produtosCarrinho.push_back(novoProduto);
    }
  carrinhoPrincipal.precoTotal = calcularPrecoCarrinho();
}

void atualizarHud(){
  tft.fillRect(0, 0, 320, 30, TFT_DARKGRAY); // Barra superior
  tft.setTextColor(TFT_WHITE);
  tft.drawString("Produto " + String(produtos[pagina].codigo), (160+(tft.textWidth(produtos[pagina].codigo)/2)), 3, 3);
  desenharBotao(botoes[0]); // <
  desenharBotao(botoes[1]); // >
  desenharBotao(botoes[2]); // Adicionar

  tft.fillRect(0, 210, 320, 30, TFT_DARKGRAY); // Barra inferior
  tft.setTextColor(TFT_LIGHTGREEN);
  tft.drawString("Carrinho (" + String(carrinhoPrincipal.produtosCarrinho.size()) +  ")  -  Preço: R$" + String(carrinhoPrincipal.precoTotal), 5, 212);

} 

void desenharBotao(Botao &b){
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(MC_DATUM);
  if(seletor == b.codigo){
    b.selecionado = true;
    tft.drawRect(b.bounds[0], b.bounds[1], b.bounds[2], b.bounds[3], TFT_DARKGREEN);
    tft.drawString(b.nome, b.bounds[0] + (b.bounds[2]/2), b.bounds[1] + (b.bounds[3]/2), 3);
  } else{
    tft.drawRect(b.bounds[0], b.bounds[1], b.bounds[2], b.bounds[3], TFT_DARKGREY);
    tft.drawString(b.nome, b.bounds[0] + (b.bounds[2]/2), b.bounds[1] + (b.bounds[3]/2), 3);
  }
}

void mostrarPagina(int pagina){
  if(pagina == 99){
    criarTelaBloqueio();
  }
  else {
    mostrarSecaoProduto(pagina);
  }
}

void mostrarSecaoProduto(int pagina){
  //foto (5 de margem direita e 5 de margem superior (x, y == 5, 35), borda de 3px; (150width, 175height))
    tft.drawString(produtos[pagina].nome, 160, 35, 3); //Nome prod
    tft.drawString("Preço: ", 160, 65, 3); //Preco:
    tft.drawString(String(produtos[pagina].preco), 160+tft.textWidth("Preço : ")+5, 65);//R$valor
    tft.drawString("Estoque: ", 160, 95, 3); //QuantidadeEstoque:
    tft.drawString(String(produtos[pagina].quantidadeEstoque), 160+tft.textWidth("Estoque: ")+5, 95); //String(int(qtd))
    desenharBotao(botoes[3]);
    desenharBotao(botoes[4]);
}

void criarProduto(String nome, double preco, int quantidadeEstoque){
  Produto novoProduto;
  novoProduto.codigo = qtdProdutos;
  novoProduto.nome = nome;
  novoProduto.preco = preco;
  novoProduto.quantidadeEstoque = quantidadeEstoque;

  produtos.push_back(novoProduto);
  qtdProdutos = produtos.size();
}

void criarBotao(String nome, int x, int y, int width, int height, bool selecionado){
  Botao novoBotao;
  novoBotao.codigo = qtdBotoes;
  novoBotao.nome = nome;
  novoBotao.bounds[0] = x;
  novoBotao.bounds[1] = y;
  novoBotao.bounds[2] = width;
  novoBotao.bounds[3] = height;
  novoBotao.selecionado = selecionado;

  botoes.push_back(novoBotao);
  qtdBotoes = botoes.size();
}