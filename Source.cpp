#include <windows.h>

// 1. Khai báo hàm Window Procedure để xử lý sự kiện
//LRESULT: Kiểu dữ liệu trả về (thực chất là một số nguyên dài - long). Nó biểu thị kết quả của việc xử lý sự kiện.
//CALLBACK: Quy ước gọi hàm (__stdcall). Chỉ thị cho trình biên dịch rằng hàm này sẽ được Hệ điều hành gọi ngược lại
//HWND: Kiểu dữ liệu đại diện cho một cửa sổ trong Windows. Tin nhắn được gửi đến chính xác cửa sổ này.
//UINT: Đại diện cho mã số của thông điệp (message) mà cửa sổ nhận được như: 
// WM_PAINT (vẽ lại cửa sổ), WM_LBUTTONDOWN (click chuột trái), WM_CLOSE (đóng cửa sổ).
//WPARAM và LPARAM: Hai tham số bổ sung đi kèm với mỗi thông điệp. 
//Chúng có thể chứa các giá trị khác nhau tùy thuộc vào loại thông điệp.
//Ví dụ: Nếu tin nhắn là "nhấn phím" (WM_KEYDOWN), thì WPARAM sẽ chứa mã của phím đó (phím A, phím B...),
//LPARAM chứa các thông tin như phím đó có bị giữ lâu hay không.
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, PSTR szCmdLine, int iCmdShow) {
    static TCHAR szAppName[] = TEXT("MyWindowClass");
    HWND        hwnd;
    MSG         msg;
    WNDCLASS    wndclass;

    // Đăng ký lớp cửa sổ
    //wndclass.style: CS_HREDRAW | CS_VREDRAW có nghĩa là cửa sổ sẽ được vẽ lại toàn bộ nếu người dùng thay đổi chiều rộng hoặc chiều cao.
    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    //wndclass.lpfnWndProc: Gán hàm WndProc để xử lý mọi sự kiện của cửa sổ này (như click chuột, gõ phím).
    wndclass.lpfnWndProc = WndProc;
    //cbClsExtra và cbWndExtra: Hai tham số này dùng để yêu cầu hệ điều hành cấp phát thêm các byte bộ nhớ dự phòng.
    //cbClsExtra: Đây là số lượng byte bổ sung được cấp phát sau cấu trúc lớp cửa sổ. 
    //Bộ nhớ này được chia sẻ bởi tất cả các cửa sổ thuộc cùng một lớp này.
    //cbWndExtra: Đây là số lượng byte bổ sung được cấp phát cho mỗi thực thể (instance) cửa sổ riêng biệt.
    //Nếu tạo 10 cửa sổ từ lớp này, mỗi cửa sổ sẽ có một khoảng bộ nhớ riêng nếu giá trị này khác 0.
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.hInstance = hInst;
	//hIcon:  Biểu tượng (icon) đại diện cho cửa sổ.
    //NULL: Tham số thứ nhất là NULL nghĩa là đang sử dụng các biểu tượng có sẵn của hệ thống Windows (predefined icons).
	//IDI_APPLICATION: Biểu tượng ứng dụng mặc định (thường là biểu tượng cửa sổ trắng với các góc vuông).
    //Có thể thay bằng IDI_ERROR, IDI_WARNING để thấy biểu tượng khác.
    wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	//hCursor: Con trỏ chuột khi di chuyển vào vùng cửa sổ này.
    //NULL: Sử dụng con trỏ mặc định của hệ thống.
    //IDC_ARROW: Kiểu con trỏ hình mũi tên quen thuộc. 
    //Nếu thay bằng IDC_WAIT, con trỏ sẽ luôn là hình vòng tròn xoay (đang bận).
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	//lpszMenuName: Tên menu gắn với cửa sổ này. NULL nghĩa là không có menu.
    //Kết quả là khi cửa sổ hiện ra, nó sẽ không có hàng chữ như File, Edit, View, Help ở ngay dưới thanh tiêu đề.
    wndclass.lpszMenuName = NULL;
    wndclass.lpszClassName = szAppName;

    if (!RegisterClass(&wndclass)) return 0;

    // Yêu cầu 1: Thay đổi tiêu đề của cửa sổ tại đây ("Bài tập WinAPI")
    //WS_OVERLAPPEDWINDOW: Kiểu cửa sổ chuẩn (có đủ nút đóng, thu nhỏ, phóng to và có thể kéo giãn).
    //CW_USEDEFAULT: Để Windows tự chọn vị trí xuất hiện của cửa sổ trên màn hình.
    //hWndParent:NULL-Cửa sổ cha. NULL nghĩa là đây là cửa sổ cấp cao nhất (Top-level window).
    //hMenu:NULL-Thực đơn (Menu) riêng cho cửa sổ này. NULL nghĩa là dùng Menu mặc định của lớp cửa sổ.
    //lpParam:NULL-Con trỏ tới dữ liệu bổ sung. Thường dùng trong các ứng dụng phức tạp.
    hwnd = CreateWindow(szAppName, TEXT("Bài tập WinAPI"),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        600, 400, // Kích thước cửa sổ
        NULL, NULL, hInst, NULL);

    ShowWindow(hwnd, iCmdShow);
	// Cập nhật cửa sổ (gửi tin nhắn WM_PAINT để vẽ lại cửa sổ). 
    //UpdateWindow sẽ vượt cấp. Nó bỏ qua hàng đợi tin nhắn và gọi thẳng vào WndProc.
    UpdateWindow(hwnd);

    // Vòng lặp tin nhắn
    //&msg: Địa chỉ của cấu trúc MSG để chứa thông tin tin nhắn lấy được.
	//NULL: Không lọc tin nhắn theo cửa sổ cụ thể nào. Lấy tất cả tin nhắn từ mọi cửa sổ của ứng dụng.
	//0, 0: Lấy tất cả các tin nhắn (từ 0 đến 0 là toàn bộ phạm vi).
    while (GetMessage(&msg, NULL, 0, 0)) {
        //Nó chuyển đổi các mã phím ảo (virtual-key messages) thành các tin nhắn ký tự (WM_CHAR).
        TranslateMessage(&msg);
        //DispatchMessage yêu cầu Windows gửi tin nhắn đó tới đúng hàm WndProc (Window Procedure) của cửa sổ liên quan để xử lý.
        DispatchMessage(&msg);
    }
	//msg.wParam: Chứa "mã thoát" (exit code) của ứng dụng. 
    return msg.wParam;
}

// Hàm xử lý sự kiện cửa sổ
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    //hdcHDC hdc: Viết tắt của Handle to Device Context. 
    // Đây là một "ngữ cảnh thiết bị" hay hiểu đơn giản là một "tờ giấy vẽ". 
    // Bạn cần nó để có thể vẽ bất cứ thứ gì (chữ, hình tròn, đường thẳng) lên cửa sổ.
    HDC         hdc;
    //PAINTSTRUCT ps: Cấu trúc chứa thông tin về việc vẽ, ví dụ như vùng nào của cửa sổ cần được vẽ lại.
    PAINTSTRUCT ps;
    //RECT rect: Cấu trúc gồm 4 giá trị $(left, top, right, bottom)$ xác định một hình chữ nhật. 
    // Chúng ta dùng nó để lấy kích thước vùng làm việc của cửa sổ.
    RECT        rect;
    TCHAR       szText[] = TEXT("Programming C for windows");

    switch (message) {
        // Yêu cầu 3: In dòng chữ ra trung tâm khi vẽ cửa sổ
    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);

        // Lấy kích thước hiện tại của vùng làm việc (Client Area)
        GetClientRect(hwnd, &rect);

        // Sử dụng DrawText với cờ căn giữa cực kỳ nhanh chóng
        // Hoặc tính toán tọa độ trung tâm để dùng TextOut
        //cchText:-1-Độ dài chuới: Nếu để -1, Windows sẽ tự động đếm độ dài chuỗi (dựa trên ký tự kết thúc \0).
        DrawText(hdc, szText, -1, &rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

        EndPaint(hwnd, &ps);
        return 0;

        // Yêu cầu 2: Xử lý khi click vào nút đóng (x)
    case WM_CLOSE:
        if (MessageBox(hwnd, TEXT("Bạn có muốn thoát không?"), TEXT("Xác nhận"),
            MB_YESNO | MB_ICONQUESTION) == IDYES) {
            DestroyWindow(hwnd); // Nếu chọn Yes thì phá hủy cửa sổ
        }
        // Nếu chọn No thì không làm gì cả (cửa sổ vẫn giữ nguyên)
        return 0;

    case WM_DESTROY:
		// Kết thúc chương trình
        //Khi bạn gọi PostQuitMessage(0), giá trị 0 này sẽ được đặt vào tham số wParam của thông điệp WM_QUIT.
		// Điều này cho phép bạn truyền mã thoát (exit code) từ hàm WinMain trở lại hệ điều hành.
		//Kết thúc vòng lặp tin nhắn trong hàm WinMain.
        PostQuitMessage(0);
        return 0;
    }
	// Mặc định: Sử dụng xử lý mặc định của Windows cho các thông điệp không được xử lý ở trên
    return DefWindowProc(hwnd, message, wParam, lParam);
}