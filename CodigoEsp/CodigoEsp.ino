#define motor1 27
#define motor2 12

class Vector {
  public:
    void changeRectVec(float x, float y) {
      X = x;
      Y = y;
      module = sqrt(x*x+y*y);
      directio = atan2(y, x);
    }
    void changePolaVec(float Module, float Direction) {
      module = Module;
      directio = Direction;
      X = cos(Direction) * Module;
      Y = sin(Direction) * Module;
    }
    friend float getX(Vector vec) {
      return vec.X;
    }
    friend float getY(Vector vec) {
      return vec.Y;
    }
    friend float getModule(Vector vec) {
      return vec.module;
    }
    friend float getDirection(Vector vec) {
      return vec.directio;
    }
  private:
    float module;
    float directio;
    float X;
    float Y;
};

Vector motor1Vec;
Vector motor2Vec;

void setup() {
  Serial.begin(9600);
  //configure the motors
  pinMode(motor1, OUTPUT);
  pinMode(motor2, OUTPUT);

  motor1Vec.changeRectVec(10, 5);
  motor2Vec.changePolaVec(5, 0.523599);
}

void loop() {
  if(Serial.available()){
    Serial.println(Serial.readString());
    analogWrite(motor1, toInt(Serial.readString()));
  }
}

Vector sumVectors(Vector v1, Vector v2) {
  Vector newVec;
  newVec.changeRectVec(getX(v1)+getX(v2), getY(v1)+getY(v2));
  return newVec;
}
