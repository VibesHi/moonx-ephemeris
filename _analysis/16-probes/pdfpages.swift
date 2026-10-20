// Print the text of a page range of a PDF using macOS PDFKit (proper font/ToUnicode handling).
import Foundation
import PDFKit
let args = CommandLine.arguments
guard args.count >= 4, let doc = PDFDocument(url: URL(fileURLWithPath: args[1])) else { print("usage/open failed"); exit(1) }
let a = Int(args[2])!, b = Int(args[3])!
print("pages in document: \(doc.pageCount)")
for i in max(0, a)..<min(doc.pageCount, b) {
    if let p = doc.page(at: i) { print("===== page index \(i) label \(p.label ?? "-") ====="); print(p.string ?? "") }
}
