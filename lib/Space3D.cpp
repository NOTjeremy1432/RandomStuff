#ifndef Space3D_cpp
#define Space3D_cpp

#define _USE_MATH_DEFINES

#include <cmath>

 class Vector3{
    public:
    double x;
    double y;
    double z;

    Vector3(double x,double y,double z){
        this->x = x;
        this->y = y;
        this->z = z;
    }
    Vector3(){
        this->x = 0;
        this->y = 0;
        this->z = 0;
    }

    Vector3 operator*(const double Scale){
        Vector3 result;
        result.x = this->x * Scale;
        result.y = this->y * Scale;
        result.z = this->z * Scale;
        return result;
    }

    Vector3 operator/(const double Scale){
        Vector3 result;
        result.x = this->x / Scale;
        result.y = this->y / Scale;
        result.z = this->z / Scale;
        return result;
    }

    Vector3 operator+(const Vector3 A){
        Vector3 result;
        result.x = this->x + A.x;
        result.y = this->y + A.y;
        result.z = this->z + A.z;
        return result;
    }

     Vector3 operator-(const Vector3 A) const {
        Vector3 result;
        result.x = this->x - A.x;
        result.y = this->y - A.y;
        result.z = this->z - A.z;
        return result;
    }

    

    static double DOT(Vector3 A, Vector3 B){
        return (A.x*B.x) + (A.y*B.y) + (A.z*B.z);
    }

    static double Lenght(Vector3 A){
        return sqrt(DOT(A,A));
    }

    static Vector3 Projection(Vector3 A, Vector3 B){
        return (B * (DOT(A,B) / DOT(B,B)));
    }

    static  Vector3 Normalize(Vector3 A){
        return A / Lenght(A);
    }

    static Vector3 Reflected(Vector3 A, Vector3 Normal){
       return Normalize(A) - Normal * (2.0 * DOT(Normalize(A),Normal));
    }
    static Vector3 Zhat(Vector3 A, Vector3 B){
        return A - Projection(A , B);
    }
    

};

class Rotation2 {
    public:
    double pitch;
    double yaw;

    Rotation2(double pitch, double yaw){
        this->pitch = pitch;
        this->yaw = yaw;
    }
     Rotation2(){
        this->pitch = 0;
        this->yaw = 0;
    }

    static double DegToRad(double Deg){
        return (Deg * M_PI / 180);
    }

    static double RadToDeg(double Rad){
        return (Rad * 180 / M_PI);
    }

    static Rotation2 DegToRad(Rotation2 Deg){
        Rotation2 result; 
        result.pitch = DegToRad(Deg.pitch);
        result.yaw = DegToRad(Deg.yaw);
        return result;
    }

    static Rotation2 RadToDeg(Rotation2 Rad){
        Rotation2 result;
        result.pitch = RadToDeg(Rad.pitch);
        result.yaw = RadToDeg(Rad.yaw);
        return result;
    }

    static Vector3 RotationToVector(Rotation2 Rot){
        return {cos(DegToRad(Rot.yaw))*cos(DegToRad(Rot.pitch)) , sin(DegToRad(Rot.yaw)) * cos(DegToRad(Rot.pitch)) , sin(DegToRad(Rot.pitch))};
    }

    static Rotation2 VecotrToRotation(Vector3 Direction){
        Rotation2 result;
        result.pitch = RadToDeg(atan2(Direction.z , sqrt(Direction.x*Direction.x + Direction.y * Direction.y)));
        result.yaw = RadToDeg(atan2(Direction.y , Direction.x));
        return result;
    }

        Rotation2 operator+(const Rotation2 A){
        Rotation2 result;
        result.pitch = this->pitch + A.pitch;
        result.yaw = this->yaw + A.yaw;
        return result;
    }   


};

#endif