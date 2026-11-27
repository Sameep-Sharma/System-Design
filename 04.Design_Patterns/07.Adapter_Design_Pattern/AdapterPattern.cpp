#include<bits/stdc++.h>
using namespace std;

//1.target interface expected by the client
class IReports {
public:
    virtual void getJSONData(const string&data) = 0;
    virtual ~IReports() {}
};

//2. Adaptee class with existing functionality
class XMLReport {
public:
    //Expect data in "name:John,age:30
    string getXMLData(const string& data) {
        // Convert the input data to XML format
        string xmlData = "<report>";
        size_t start = 0;
        size_t end = data.find(',');
        while (end != string::npos) {
            string pair = data.substr(start, end - start);
            size_t colonPos = pair.find(':');
            if (colonPos != string::npos) {
                string key = pair.substr(0, colonPos);
                string value = pair.substr(colonPos + 1);
                xmlData += "<" + key + ">" + value + "</" + key + ">";
            }
            start = end + 1;
            end = data.find(',', start);
        }
        // Handle the last pair
        string lastPair = data.substr(start);
        size_t colonPos = lastPair.find(':');
        if (colonPos != string::npos) {
            string key = lastPair.substr(0, colonPos);
            string value = lastPair.substr(colonPos + 1);
            xmlData += "<" + key + ">" + value + "</" + key + ">";
        }
        xmlData += "</report>";
        return xmlData;
    }
};

//3. Adapter class to convert XML data to JSON format
class XMLToJSONAdapter : public IReports {
  private:
    XMLReport* xmlReport;
  public:
    XMLToJSONAdapter(XMLReport* report) : xmlReport(report) {}

    void getJSONData(const string& data) override {
        string xmlData = xmlReport->getXMLData(data);
        // Convert XML to JSON format (simple conversion for demonstration)
        string jsonData = "{";
        size_t start = 0;
        size_t end = xmlData.find('<', start);
        while (end != string::npos) {
            size_t closeTagPos = xmlData.find('>', end);
            if (closeTagPos != string::npos) {
                string key = xmlData.substr(end + 1, closeTagPos - end - 1);
                size_t valueStart = closeTagPos + 1;
                size_t valueEnd = xmlData.find("</" + key + ">", valueStart);
                if (valueEnd != string::npos) {
                    string value = xmlData.substr(valueStart, valueEnd - valueStart);
                    jsonData += "\"" + key + "\":\"" + value + "\",";
                    start = valueEnd + key.length() + 3; // Move past the closing tag
                    end = xmlData.find('<', start);
                } else {
                    break; // No closing tag found
                }
            } else {
                break; // No opening tag found
            }
        }
        if (jsonData.back() == ',') {
            jsonData.pop_back(); // Remove trailing comma
        }
        jsonData += "}";
        cout << "JSON Data: " << jsonData << endl;
    }
};

//4. Client code
int main() {
    XMLReport* xmlReport = new XMLReport();
    IReports* adapter = new XMLToJSONAdapter(xmlReport);

    string data = "name:John,age:30";
    adapter->getJSONData(data);

    delete adapter;
    delete xmlReport;
    return 0;
}