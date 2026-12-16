#include"xlsx_reader.hpp"
#include<string>
#include<vector>
#include<OpenXLSX.hpp>
using namespace OpenXLSX;

static std::string cellText(const XLCellValue& v, const std::filesystem::path& path) {
    if(v.type() == XLValueType::Empty) return "";
    if(v.type() == XLValueType::String) return v.get<std::string>();
    throw ReadError("not text in " + path.string());
}

std::vector<Document> XlsxReader::read(const std::filesystem::path& path) const{
    XLDocument d;
    try { d.open(path.string()); }
    catch(const std::exception& e) {
        throw ReadError("cannot open Excel file " + path.string() + ": " + e.what());
    }
    auto wb = d.workbook();
    auto ws = wb.worksheet(wb.worksheetNames()[0]);
    std::size_t tid = -1, cid = -1;
    for(uint16_t c = 1; c <= ws.columnCount(); c++) {
        XLCellValue v = ws.cell(1, c).value();
        if(v.type() != XLValueType::String) continue; 
        std::string nm = cellText(v, path);
        if(nm == "title") tid = c;
        if(nm == "content") cid = c;
    }
    if(tid == -1 || cid == -1) throw ReadError("no title or content in " + path.string());

    std::vector<Document> res;
    for(uint32_t r = 2; r <= ws.rowCount(); r++) {
        XLCellValue t = ws.cell(r, tid).value();
        XLCellValue c = ws.cell(r, cid).value();
        if(t.type() == XLValueType::Empty && c.type() == XLValueType::Empty) continue;
        res.emplace_back(Document{path, cellText(t, path), cellText(c, path)});
    }
    d.close();
    return res;
}