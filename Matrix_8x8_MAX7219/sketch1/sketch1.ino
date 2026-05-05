

////////////////////////////////////////////////////////////////
#define DelaySPI delayMicroseconds(1);//delay(100); //Если нада задержка для понимания что происходит

// структура для № портов
struct wire{
  uint8_t din;
  uint8_t _cd; 
  uint8_t clk;
};
typedef struct wire;

// перечисление для команд
enum comand{
  SetLine_0=0x00, 
  SetLine_1,
  SetLine_2,
  SetLine_3,
  SetLine_4,
  SetLine_5,
  SetLine_6,
  SetLine_7,
  SetLine_8,
  DecodeMode=0x09,  // 0     не декодировать
  Intensity=0xa,    // 0 - f интенсивность свечения
  ScanLimit=0x0b,   // 7     все биты учитывать   
  Shutdown=0x0c,    // 0 - 1 выключить/включить вывод на светодиоды
  Test=0x0f,        // 0 - 1 выключить/включить тестовый режим
};
typedef enum comand;

// Процедуры для отсылки команд
inline void SendComand(wire* wire,   // подключонные порты
                        comand cmd,  // индекс команды
                        uint8_t arg  // аргумент команды
                        ){
      uint16_t data = ((uint16_t)cmd<<(uint16_t)8)|(uint16_t)arg;
      Send(wire, data);                           
}
// Команды установки битов (для удобства, она идентична предыдущей)
inline void SetBits(wire* wire,   // подключонные порты
                    uint8_t line, // 1-8       адрес тоесть строка
                    uint8_t bits  // 0x00-0xff биты
                    ){
      uint16_t data = ((uint16_t)line<<(uint16_t)8)|(uint16_t)bits;
      Send(wire, data);
}

// Процедура для отсылки данных в MAX7219
void Send(wire* w,uint16_t Data)
{
  digitalWrite(w->clk, LOW);
  DelaySPI
  digitalWrite(w->_cd, LOW);  
  DelaySPI
  for(int i=0;i<16;i++){
    digitalWrite(w->clk, LOW);
    uint8_t bit_send = (Data>>(15-i))&0x01;
    digitalWrite(w->din, bit_send);
    DelaySPI
    digitalWrite(w->clk, HIGH);
    DelaySPI
  }
  digitalWrite(w->_cd, HIGH);
}

// Процедура для инициализации связи с MAX7219
void InitWire(wire* w)
{
  digitalWrite(w->_cd, HIGH);// включаем поддтягивающий резистор
  delay(100);
  pinMode(w->din, OUTPUT);
  pinMode(w->_cd, OUTPUT);
  pinMode(w->clk, OUTPUT);
}
// Процедура для инициализации MAX7219
void InitMax(wire* w, int count=1)
{
  SendComand(w,comand::Shutdown,0x00);
  SendComand(w,comand::Shutdown,0x01);
  //SendComand(w,comand::DecodeMode,0x00);  //не обязательно
  SendComand(w,comand::Intensity,0x0F);   //не обязательно
  SendComand(w,comand::ScanLimit,0x07);
  for(int i=0;i<count;i++)
  {
    SendComand(w,comand::Test,0x01);
  }
  // выключаем все светодиоды
  for(int i=0;i<count;i++)
  {
    for(int j=1;j<=8;j++)
    {
      SetBits(w,j,0x00); //ВСЁ ГАСИМ - все светодиоды тушим, но они светятся, так как тест включон
    }
  }
  delay(1000);//  ждём включённый тест 1 сек.
  for(int i=0;i<count;i++)
  {
    SendComand(w,comand::Test,0x00);
  }
}
///////////////////////////////////////////////////////////////

uint8_t matrix[4][8]={
              {0b00111100,
               0b01000010,
               0b01000010,
               0b01000010,
               0b01000010,
               0b01000010,
               0b01000010,
               0b00111100},

              {0b00001000,
               0b00011000,
               0b00101000,
               0b00001000,
               0b00001000,
               0b00001000,
               0b00001000,
               0b00111110},

              {0b00111100,
               0b01000010,
               0b00000100,
               0b00001000,
               0b00010000,
               0b00100000,
               0b01000000,
               0b01111110},

              {0b00111100,
               0b00000100,
               0b00001000,
               0b00010000,
               0b00111100,
               0b00000010,
               0b00000010,
               0b01111100},
               };

void setup() {

  wire w={4,3,2};//din, cd, clk - пины для подключения
  InitWire(&w);
  InitMax(&w,1);// 1 микросхемa

  for(int8_t i=0;i<4;i++)
  {
    delay(1000);
    for(int8_t j=0;j<8;j++)
    {
      SetBits(&w,j+1,matrix[i][j]);
    }
  }

  return;
}

void loop() {
  // put your main code here, to run repeatedly:

}
