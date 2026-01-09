#include <Windows.h>

//HINSTANCE hst: Handle to Instance: Mã định danh của chương trình hiện tại trong bộ nhớ.
//HINSTANCE preHst: Previous Instance: Luôn luôn là NULL trong các phiên bản Windows hiện đại.
//PSTR cmdLine: Command Line: Chứa các đối số dòng lệnh dưới dạng chuỗi (tương tự argv trong hàm main).
//int nShow: Show State: Chỉ thị cách cửa sổ sẽ hiển thị (phóng to, thu nhỏ, hay bình thường).
int WINAPI WinMain(HINSTANCE hst, HINSTANCE preHst, PSTR cmdLine, int nShow) {
	int Result;
	do
	{
		//NULL: Cửa sổ cha (Owner window). NULL nghĩa là nó không thuộc về cửa sổ nào khác.
		Result = MessageBox(NULL, TEXT("Do you want to stop the program"), TEXT("Question")
			, MB_YESNO | MB_ICONQUESTION);
	} while (Result == IDNO);
	return 0;
}