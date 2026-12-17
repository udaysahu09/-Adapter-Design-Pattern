#include<iostream>
#include<string>
using namespace std;
// 1. Target interface expected by the client
class IReports{
    public:
    // now takes the raw data string and return JSON
    virtual string getJsonData(const string& data)=0;
    virtual ~IReports(){}
};
// 2. Adoptee: provides the XML data from a raw input
class XmlDataProvider{
    public:
    // Expect data in "name:id" formate (e.g."Alice:42")
    string getXmlData(const string& data){
        size_t sep = data.find(':');
        string name = data.substr(0,sep);
        string id = data.substr(sep+1);
        return "<user>"
                "<name>" + name + "</name>"
                "<id>" + id + "</id>"
                "</user>";
    }
};
// 3. Adapter: implements IReports by converting XML -> JSON
class XmlDataProviderAdopter : public IReports{
    private:
    XmlDataProvider* xmlProvider;
    public:
    XmlDataProviderAdopter(XmlDataProvider* provider){
        this->xmlProvider =provider;
    }
    string getJsonData(const string& data)override{
        // 1. Get XML from the adoptee
        string xml =xmlProvider->getXmlData(data);
        // 2. Naïvely parse out <name> and <id> values
        size_t startName = xml.find("<name>")+6;
        size_t endName = xml.find("</name>");
        string name = xml.substr(startName,endName- startName);

        size_t startId = xml.find("<id>")+4;
        size_t endId = xml.find("</id>");
        string id = xml.substr(startId,endId - startId);
        // 3. Build and retun JSON
        return "{\"name\":\"" + name + "\",\"id\":" + id + "}";

    }

};
// 4. Client code works onnly with IReports
class Client{
    public:
    void getReport(IReports* report,string rawData){
        cout<< "Processed JSON: "
        << report->getJsonData(rawData)
        <<endl;
    }
};
int main(){
    // 1. Create the adaptee
    XmlDataProvider* xmlProv = new XmlDataProvider();
    // 2. Make our adapter
    IReports* adapter = new XmlDataProviderAdopter(xmlProv);
    // 3. Give it some raw data
    string rawData = "Alice:42";
    Client* client = new Client();
    client->getReport(adapter,rawData);
    // → Processed JSON: {"name":"Alice", "id":42}

    // 5. Cleanup
    delete adapter;
    delete xmlProv;
    return 0;
}