#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

class googleDocs{
private:
    vector<string> docElements;
    string renderedDoc;

public:
    void addText(string text){
        docElements.push_back(text);
    }

    void addImage(string path){
        docElements.push_back(path);
    }

    string renderDocument(){
        if (renderedDoc.empty()){
            string result;

            for (auto ele : docElements){
                if ((ele.size() > 4) && (ele.substr(ele.size() - 4) == ".png" ||
                                         ele.substr(ele.size() - 4) == ".jpg" ||
                                         ele.substr(ele.size() - 5) == ".jpeg" ||
                                         ele.substr(ele.size() - 5) == ".heic")
                    ){
                        result += "---------------------------------------------------\n[Image : " + ele + "]" + "\n---------------------------------------------------\n";
                }
                else{
                    result += ele + "\n";
                }
            }
            renderedDoc = result;
        }

        return renderedDoc;
    }

    void saveToFile(){
        ofstream file("version1Doc.txt");

        if (file.is_open()){
            file << renderDocument();
            file.close();

            cout << "Document saved as version1Doc.txt" << endl;
        }
        else{
            cout << "Failed to open file for writting the document!" << endl;
        }
    }
};

int main(){
    googleDocs doc;

    doc.addText("Hello This is Deepak Kumar Singh");
    doc.addImage("profile.heic");
    doc.addImage("hero.heic");
    doc.addText("I am persuing B.Tech in CSE from BPMCE Madhepura");

    doc.saveToFile();
    cout << doc.renderDocument() << endl;

    return 0;
}