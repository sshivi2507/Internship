#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

struct Parameter
{
    string paramName;
    string paramValue;
};

int main()
{
    vector<Parameter> parameters = {
        {"DBSkipRecords", "1"},
        {"DBStripLeadSpaces", "true"},
        {"DBStripTrailSpaces", "true"},
        {"DBStripQuotes", "true"},
        {"PrintAction", "Range"},
        {"PrintType", "Sheets"},
        {"PrintRangeFrom", "1"},
        {"PrintRangeTo", "10"},
        {"PDFNonImposed", "true"},
        {"CreateJobStage", ""},
        {"PrintCopies", "1"},
        {"CreateJobIndex", "1"},
        {"CreateJobCount", "1"},
        {"lastInstanceOfLastJob", "true"},
        {"SplitsCommonUuid", "1200179f-814f-4eda-aad1-84cf46898413"},
        {"PaperSize", "From impp"},
        {"JobOutputFormat", "pdf"},
        {"JobOutputType", "fast"},
        {"UniqueJobID", "141558381"},
        {"PDFPreset", "[High Quality Print]"},
        {"cleanuptempdata", "false"},
        {"usehpdassets", "false"},
        {"OnMissingImages", "Warn"},
        {"OnMissingFonts", "Warn"},
        {"pdfvttype", "plain"}
    };

    try
    {
        ofstream file("ActionParams.xml");

        if (!file.is_open())
        {
            throw runtime_error("Unable to create XML file.");
        }

        file << "<ActionParams version=\"Composer 2.0\">" << endl;

        for (const auto &p : parameters)
        {
            file << "    <Parameter ParamName=\"" << p.paramName
                 << "\" ParamValue=\"" << p.paramValue << "\"/>" << endl;
        }

        file << "</ActionParams>" << endl;

        file.close();

        cout << "XML file created successfully." << endl;
    }
    catch (const exception &e)
    {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}