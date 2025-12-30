#include<iostream>
#include<fstream>
#include<vector>
using namespace std;

class docElement{
    public:
    virtual string render() = 0;
};

class textElement : public docElement{
    private:
    string text;

    public:
    textElement(string text){
        this->text = text;
    }

    string render(){
        return text;
    }
};

class imgElement : public docElement{
    private:
    string imgPath;

    public:
    imgElement(string imgPath){
        this->imgPath = imgPath;
    }

    string render(){
        return "[ Image: " + imgPath + "]";
    }
};

class newLineElement : public docElement{
    public:
    string render(){
        return "\n";
    }
};

class tabSpaceElement : public docElement{
    public:
    string render(){
        return "\t";
    }
};

class document{
    private:
    vector<docElement *> docElements;

    public:
    void addElement(docElement* element){
        docElements.push_back(element);
    }

    string render(){
        string result = "";

        for(auto element : docElements){
            result += element->render();
        }

        return result;
    }
};

class persistence{
    public:
    virtual void save(string data) = 0;
};

class fileStorage : public persistence{
    public:
    void save(string data){
        ofstream outFile("version2Doc.txt");

        if(outFile){
            outFile << data;
            outFile.close();
            cout<<"Document saved to version2Doc.txt"<<endl;
        }
        else{
            cout<<"Failed to open file for writing!"<<endl;
        }
    }
};

class DBStorage : public persistence{
    public:
    void save(string data){
        cout<<"Document saved to Database! -> \n"<<data<<endl;
    }
};

class googleDoc{
    private:
    document* doc;
    persistence* storageType;
    string renderDoc;

    public:
    googleDoc(document* doc, persistence* storageType){
        this->doc = doc;
        this->storageType = storageType;
    }

    void addText(string text){
        doc->addElement(new textElement(text));
    }

    void addImage(string imgPath){
        doc->addElement(new imgElement(imgPath));
    }

    void addNewLine(){
        doc->addElement(new newLineElement());
    }

    void addTabSpace(){
        doc->addElement(new tabSpaceElement());
    }

    string renderDocument(){
        if(renderDoc.empty()){
            renderDoc = doc->render();
        }

        return renderDoc;
    }

    void saveDocument(){
        storageType->save(renderDocument());
    }
};


int main(){
    document* doc = new document();
    persistence* storage = new fileStorage();

    googleDoc* editor = new googleDoc(doc, storage);

    editor->addText("Hello This is Deepak Kumar.");
    editor->addNewLine();
    editor->addText("I am persuing B.Tech in CSE Branch from B. P. Mandal College of Engineering, Madhepura.");
    editor->addNewLine();
    editor->addTabSpace();
    editor->addText("This is my profile picture!");
    editor->addNewLine();
    editor->addText("-------------------------------------------------------------------------------------");
    editor->addNewLine();
    editor->addTabSpace();
    editor->addImage("Profile.heic");
    editor->addNewLine();
    editor->addText("-------------------------------------------------------------------------------------");
    editor->addNewLine();
    editor->addText("-------------------------------------------------------------------------------------");
    editor->addNewLine();
    editor->addText("Thank You");

    editor->saveDocument();
    cout<<editor->renderDocument()<<endl;

    return 0;
}