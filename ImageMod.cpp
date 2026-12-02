#include "lib/Imagething.cpp"
#include <iostream>

string name = "converted.bmp";

using namespace std;

PixleData ImageMOD(PixleData input){
    PixleData output;
    output.blue = AiInvert(input.blue);
    output.green = AiInvert(input.green);
    output.red = AiInvert(input.red);
    return output;
}

int main() {
    try{
    Bitmap input; 


    input = ReadImage(name);
   // WriteImage(input, "colortest.bmp");

   input.data = ImageMOD(input.data);

    WriteImage(input,"Inverted.bmp");
    }
    catch(string error) {
        cout << error;
    }
    catch(const std::exception& e){
        cout << e.what() << endl;
    }
    catch(const char* error){
        cout << error << endl;
    }

    return 0;
}