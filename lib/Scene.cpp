#ifndef Scenes_cpp
#define Scenes_cpp

#define _USE_MATH_DEFINES
#include "Space3D.cpp"
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <cstdint>
#include <random>
#include <omp.h>

using namespace std;

random_device rd;
mt19937 gen(rd());
uniform_real_distribution<> RandomDist(-1,1);

class rgb{
    public:
    int r = 0;
    int g = 0;
    int b = 0;

    void colorCombine(const rgb& B){
        r = (static_cast<double>(r) / 255.0) * B.r;
        g = (static_cast<double>(g) / 255.0) * B.g;
        b = (static_cast<double>(b) / 255.0) * B.b;
    };

};

class Materal{
    public:
    rgb color;
    double rougness = 0;
    double lumance = 0; 
    bool isLightSouce = 0;

    void MateralCombine(Materal B){
        color.colorCombine(B.color);
        lumance += B.lumance;
    }

};
Materal blank;
class Sphere{
    public:
    Vector3 posititon; 
    double radius;
    Materal SphereMateral;
};

class Objects{
    public:
    vector<Sphere> Spheres;

    void addSphere(Sphere A){
        Spheres.push_back(A);
    }
    int NumberOfObject(){
        return Spheres.size();
    }

};

class ray{
    private:
        double ClosestDistance = INFINITY;
    public: 
    Vector3 orgin;
    Rotation2 rotation;
    double globalLight;
    Objects interactableobjects;

    Materal hitObjectMateral;
    bool hitLightSouce;
    
    int Maxbounces; 

    int MaxReflectiveTries;


    void rayInteract(){

        // start the ray at the camera and rotation

        Vector3 pos = orgin; 
        Vector3 direction = Vector3::Normalize(Rotation2::RotationToVector(rotation));

        //  
        double tr = 1.0 , tg = 1.0 , tb = 1.0;
        hitLightSouce = false;

        for(int bounce = 0; bounce < Maxbounces; bounce++){

            //find the closest sphere that the ray hits

            double closesT = INFINITY;
            int closestID = -1;

            // every sphere on the scene
            for(int id = 0; id < interactableobjects.NumberOfObject(); id++){
                const Sphere& s = interactableobjects.Spheres[id];

                Vector3 L = s.posititon - pos; // is a vector between A sphere and the ray orgin;
                double tca = Vector3::DOT(L, direction); // is the length of the projection of the L on to the the ray;
                double d2 = Vector3::DOT(L,L) - tca * tca; // the distance between the Ray and the center of the sphere squared;
                double r2 = s.radius * s.radius; 

                    if(d2 > r2) continue; // skips if the ray misses

                    double thc = sqrt(r2 - d2); // the distance from the closes point of the ray to the center of the sphere to the point at which the ray enterd the sphere;
                    double t = tca - thc; // the distace of the ray and the surface of the sphere;

                    if(t < .0000001) t = tca + thc; // If the ray is inside of the sphere;

                    if(t > .0000001 && t < closesT){ // If the sphere is closer than the last tryed on set it as closer;
                        closesT = t;
                        closestID = id;
                    }
            }

            if(closestID == -1){ // if the ray shoots into space set the color to black and break out of the bounce loop
                if(bounce == 0){
                hitObjectMateral.color.r = 0;
                hitObjectMateral.color.g = 0;
                hitObjectMateral.color.b = 0;
                } else {
                hitObjectMateral.color.r = static_cast<int>(255.0 * tr * globalLight);
                hitObjectMateral.color.g = static_cast<int>(255.0 * tg * globalLight);
                hitObjectMateral.color.b = static_cast<int>(255.0 * tb * globalLight);
                }
                break;
            }
            const Sphere& hit = interactableobjects.Spheres[closestID]; // the first sphere the ray hits;
            Vector3 P =  pos + direction * closesT; // P is the vector of the ray orgin and the Sphere Surface;
            Vector3 N = (P - hit.posititon) / hit.radius; // N is the normal vector of the Sphere hit point;

                if(Vector3::DOT(N,direction) > 0) N = N * -1.0; //If the Normal is facing inside the sphere then flip it around;

                // if a ray hits an lightsouce end the ray and do final color;

                if(hit.SphereMateral.isLightSouce){
                    double brightness = (hit.SphereMateral.lumance > 0) ? hit.SphereMateral.lumance : 1.0;  // If lumance is greater than 0 then set brightness to the lumance else set it to 1.0
                    hitObjectMateral.color.r = static_cast<int>(min(255.0 , tr * hit.SphereMateral.color.r * brightness)); // the color ouput is effected by the light;
                    hitObjectMateral.color.g = static_cast<int>(min(255.0 , tg * hit.SphereMateral.color.g * brightness));
                    hitObjectMateral.color.b = static_cast<int>(min(255.0 , tb * hit.SphereMateral.color.b * brightness));
                    hitLightSouce = true;
                    break;
                }
                // non light surface
                tr *= hit.SphereMateral.color.r / 255.0;
                tg *= hit.SphereMateral.color.g / 255.0;
                tb *= hit.SphereMateral.color.b / 255.0;
                

                // Mirror direction perfect;
                Vector3 reflected = direction - N * (2.0 * Vector3::DOT(N , direction));


                // Offset the Direction bc of the roughtness of the object
                Vector3 newDir = reflected;
                double rougness = hit.SphereMateral.rougness;

                Vector3 rnd;
                rnd.x = RandomDist(gen);
                rnd.y = RandomDist(gen);
                rnd.z = RandomDist(gen);

                if(Vector3::DOT(rnd,N) < 0) rnd = rnd * -1.0; 

                newDir = Vector3::Normalize(reflected * (1.0 - rougness) + rnd * rougness);

                pos = P + N * .0001; // move the ray orgin away from the surface of the sphere b/c of floating point errors
                direction = newDir;

                if(bounce == Maxbounces - 1){
                    hitObjectMateral.color.r = 0;
                    hitObjectMateral.color.g = 0;
                    hitObjectMateral.color.b = 0;
                }
        }
        // updates the ray orgin and rotation of the ray in the dierection of the bounce and hit point; 
        orgin = pos;
        rotation = Rotation2::VecotrToRotation(direction);

    }



};



#pragma pack(push, 1)
struct BmpInfoHeader {
    uint32_t sizeofThisHeader = 40;
    int32_t width = 512;
    int32_t height = 512;
    uint16_t numberOfColorPlanes = 1;
    uint16_t colorDepth = 24;
    uint32_t compressionMethod = 0;
    uint32_t rawBitmapDataSize = 0; 
    int32_t horizontalResolution = 3780;
    int32_t VerticalResolution = 3780;
    uint32_t colorTableEntreis = 0;
    uint32_t importantColors = 0;
};

struct BmpHeader{
    char bitmapSignatureBytes[2] = {'B','M'};
    uint32_t sizeOfBitmapFile = 0; // DEFINE AS the size of BmpInfoHeader + size of BmpHeader + (height * widith * 3) for 24 bit color
    uint32_t reservedBytes = 0;
    uint32_t pixleDataOffset = 0; // sizeof(BmpInfoHdader) + sizeof(BmpHeader)

};
#pragma pack(pop)

void SaveToBitMap(const vector<vector<rgb>>& data,string filename){
    BmpInfoHeader InfoHeader;
   
    BmpHeader BmpHeader;

    InfoHeader.width = data[0].size();
    InfoHeader.height = data.size();
    InfoHeader.sizeofThisHeader = static_cast<uint32_t>(sizeof(InfoHeader));

    BmpHeader.pixleDataOffset = static_cast<uint32_t>(14 + 40);

    

    uint32_t rowSize = (InfoHeader.width * 3 + 3) & ~3;
    InfoHeader.rawBitmapDataSize = rowSize * InfoHeader.height;

    BmpHeader.sizeOfBitmapFile = (14 + 40 + InfoHeader.rawBitmapDataSize);

    ofstream fout(filename, ios::binary);

    fout.write((char *) &BmpHeader, 14);
    fout.write((char *) &InfoHeader, 40);

    uint8_t paddingSize = rowSize - InfoHeader.width*3;
    uint8_t padding[3] = {0,0,0};

    for(int y = InfoHeader.height -1; y >= 0; y--){
        for(int x = 0; x < InfoHeader.width; x++){

            uint8_t pix[3] {
                static_cast<uint8_t>(data[y][x].b),
                static_cast<uint8_t>(data[y][x].g),
                static_cast<uint8_t>(data[y][x].r)
            };
            // adj to bitmap colors


            fout.write((char *) &pix, 3);
        }
        fout.write((char *)padding, paddingSize);
    }

    


}


Rotation2 PixleRotation(int CameraHeight, int CameraWidith, int currentHeight, int currentWidith, Rotation2 currentRotation,double fov){

    Rotation2 currentAngles;

    double tanHalfH = tan(Rotation2::DegToRad(fov) / 2);
    double tanHalfV = tanHalfH * (static_cast<double>(CameraHeight) / static_cast<double>(CameraWidith));

    double dx = (static_cast<double>(currentWidith) / static_cast<double>(CameraWidith) -.5) * 2.0;
    double dy = (static_cast<double>(currentHeight) / static_cast<double>(CameraHeight) -.5) * 2.0; 

    double yawOffsetDeg = Rotation2::RadToDeg(atan(dx * tanHalfH));
    double pitchOffsetDeg = Rotation2::RadToDeg(atan(-dy * tanHalfV));

    currentAngles.pitch = pitchOffsetDeg + currentRotation.pitch;
    currentAngles.yaw = yawOffsetDeg + currentRotation.yaw;

    return currentAngles;

}


class Camera{
    public:
        Vector3 position;
        Rotation2 rotation;
        double FOV;
        rgb black;
        int MaxBounces;
        double GlobalAllum;
        Objects subjects;
        int RaysPerPixle;
        int imageWidith;
        int imageHeight;
        vector<vector<rgb>> pixledata;
        string filename;
    
        Camera(Vector3 pos, Rotation2 rot, double fov, int Bounces, double globallight, Objects objs, int numOfRays, int Widith, int Height, string filename){
            position = pos;
            rotation = rot;
            FOV = fov;
            MaxBounces = Bounces;
            subjects = objs;
            RaysPerPixle = numOfRays;
            imageWidith = Widith;
            imageHeight = Height;
            this->filename = filename;
            GlobalAllum = globallight;
        }


    void TakePicture(){
        pixledata.assign(imageHeight, vector<rgb>(imageWidith , black));

        for(int height = 0; height < imageHeight; height ++){
            cout << height << " / " << imageHeight << endl;
            #pragma omp parallel for // MultiThreading the for loop
            for(int widith = 0; widith < imageWidith; widith++){


                // calculates the angle the ray needs to point at each pixle of the screen
                Rotation2 CurrentRotation = PixleRotation(imageHeight, imageWidith, height, widith, rotation, FOV);
                
                for(int pix = 0; pix < RaysPerPixle; pix ++){
                    rgb currentPixle; 

                    ray cameraray;
                    cameraray.Maxbounces = MaxBounces;
                    cameraray.orgin = position; 
                    cameraray.rotation = CurrentRotation;
                    cameraray.interactableobjects = subjects;
                    cameraray.globalLight = GlobalAllum;
                    cameraray.hitObjectMateral.color.r = 255;
                    cameraray.hitObjectMateral.color.g = 255;
                    cameraray.hitObjectMateral.color.b = 255;
                    cameraray.rayInteract();
                    currentPixle = cameraray.hitObjectMateral.color;
                    pixledata[height][widith].r += currentPixle.r;
                    pixledata[height][widith].g += currentPixle.g;
                    pixledata[height][widith].b += currentPixle.b;
                }
                 pixledata[height][widith].r /= RaysPerPixle;
                 pixledata[height][widith].g /= RaysPerPixle;
                 pixledata[height][widith].b /= RaysPerPixle;
            }
        }



        SaveToBitMap(pixledata, filename);
    }


};

#endif