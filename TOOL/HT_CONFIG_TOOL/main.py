import sys
import json
import os
import serial
import serial.tools.list_ports
from PyQt5.QtWidgets import (QApplication, QMainWindow, QWidget, QVBoxLayout, 
                             QHBoxLayout, QGridLayout, QLineEdit, QLabel, 
                             QPushButton, QFileDialog, QMessageBox, QComboBox, QPlainTextEdit)
from PyQt5.QtGui import QIntValidator, QIcon, QFont, QTextCursor
from PyQt5.QtCore import Qt, QThread, pyqtSignal, QTimer
import time

REGISTERS = [
    {"addr": 10, "name": "INIT_TIME", "desc": "INIT_TIME", "default": 10},
    {"addr": 11, "name": "AVG_CAP", "desc": "기준 캡값", "default": 120},
    {"addr": 12, "name": "THR_CAP", "desc": "파손 판별 캡 기준값", "default": 65},
    {"addr": 13, "name": "ERR_INTERVAL_TIME", "desc": "고장 모드 휴식 시간", "default": 24},
    {"addr": 14, "name": "CHECK_TIME", "desc": "감지 디바운스 확인 시간", "default": 10},
    {"addr": 15, "name": "DELTA_VALUE", "desc": "오염 판별 민감도", "default": 50},
    {"addr": 16, "name": "INTERVAL_TIME", "desc": "정상 모드 정기 세정 주기", "default": 60},
    {"addr": 17, "name": "DELAY_TIME", "desc": "히팅 동작 직후 휴식 시간", "default": 10},
    {"addr": 18, "name": "HEAT_PWR1", "desc": "1차 히터 파워", "default": 7},
    {"addr": 19, "name": "HEAT_TIME1", "desc": "1차 히터 동작 시간", "default": 90},
    {"addr": 20, "name": "HEAT_PWR2", "desc": "2차 히터 파워", "default": 7},
    {"addr": 21, "name": "HEAT_TIME2", "desc": "2차 히터 동작 시간", "default": 90},
    {"addr": 22, "name": "DEBUG_MODE", "desc": "디버그 활성화 여부", "default": 0},
    {"addr": 23, "name": "INIT_CMD_ADDR", "desc": "강제 INIT 계측 수행 명령", "default": 0},
    {"addr": 24, "name": "OP_MODE", "desc": "0: Passive, 1: Active", "default": 0},
    {"addr": 25, "name": "HEATER_CMD_ADDR", "desc": "1 쓰면 즉각 히터 동작", "default": 0},
    {"addr": 26, "name": "PRE_DELAY_TIME", "desc": "사전 지연 시간", "default": 1},
    {"addr": 27, "name": "TRI_EDGE", "desc": "0: Rising, 1: Falling", "default": 0},
]

DARK_THEME_QSS = """
QMainWindow {
    background-color: #2b2b2b;
}
QWidget {
    color: #e0e0e0;
    font-family: 'Segoe UI', Arial, sans-serif;
}
QLabel {
    font-size: 24px;
    font-weight: bold;
}
QLineEdit {
    background-color: #3c3f41;
    border: 2px solid #555555;
    border-radius: 6px;
    padding: 10px;
    color: #ffffff;
    font-size: 24px;
    font-weight: bold;
}
QLineEdit:focus {
    border: 2px solid #4CAF50;
    background-color: #45494a;
}
QPushButton {
    background-color: #4CAF50;
    color: white;
    border: none;
    border-radius: 8px;
    padding: 15px 25px;
    font-size: 18px;
    font-weight: bold;
}
QPushButton:hover {
    background-color: #45a049;
}
QPushButton:pressed {
    background-color: #3d8b40;
}
QPushButton:disabled {
    background-color: #555555;
    color: #888888;
}
QPushButton#saveBtn {
    background-color: #555555;
}
QPushButton#saveBtn:hover {
    background-color: #666666;
}
QPushButton#sendBtn {
    background-color: #2196F3;
    padding: 15px 20px;
    font-size: 18px;
}
QPushButton#sendBtn:hover {
    background-color: #1e88e5;
}
QComboBox {
    background-color: #3c3f41;
    border: 1px solid #555;
    border-radius: 4px;
    padding: 8px;
    color: #fff;
    min-width: 120px;
    font-size: 16px;
}
QComboBox:drop-down {
    border: 0px;
}
QComboBox QAbstractItemView {
    background-color: #2b2b2b;
    color: #ffffff;
    selection-background-color: #4CAF50;
    selection-color: #ffffff;
    outline: none;
    border: 1px solid #555555;
}
QMessageBox {
    background-color: #2b2b2b;
}
QMessageBox QLabel {
    color: #ffffff;
    font-size: 16px;
    font-weight: bold;
}
QMessageBox QPushButton {
    background-color: #4CAF50;
    color: white;
    min-width: 80px;
    padding: 8px 15px;
    border-radius: 4px;
}
QPlainTextEdit {
    background-color: #1e1e1e;
    color: #00ff00;
    font-family: 'Consolas', 'Courier New', monospace;
    font-size: 16px;
    border: 1px solid #555;
    border-radius: 4px;
}
"""

import re

class SerialReceiver(QThread):
    data_received = pyqtSignal(str)
    line_received = pyqtSignal(str)
    
    def __init__(self, serial_port):
        super().__init__()
        self.serial_port = serial_port
        self.running = True
        
    def run(self):
        buffer = ""
        while self.running and self.serial_port and self.serial_port.is_open:
            try:
                if self.serial_port.in_waiting > 0:
                    data = self.serial_port.read(self.serial_port.in_waiting).decode('utf-8', errors='replace')
                    if data:
                        self.data_received.emit(data)
                        buffer += data
                        while '\n' in buffer:
                            line, buffer = buffer.split('\n', 1)
                            self.line_received.emit(line.strip())
                else:
                    self.msleep(10)
            except Exception:
                break
                
    def stop(self):
        self.running = False
        self.wait()

class HTConfigTool(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("HT Config Tool")
        
        if getattr(sys, 'frozen', False):
            base_path = os.path.dirname(sys.executable)
        else:
            base_path = os.path.dirname(os.path.abspath(__file__))
            
        self.setWindowIcon(QIcon(os.path.join(base_path, "logo.png")))
        self.resize(1400, 850) # 가로 길이를 대폭 확장
        self.setStyleSheet(DARK_THEME_QSS)
        self.config_file = os.path.join(base_path, "config.json")
        self.inputs = {}
        
        self.serial_port = None
        self.receiver_thread = None
        self.is_reading = False # READ 버튼을 눌렀을 때만 파싱 허용
        
        self.init_ui()
        self.load_config()

    def init_ui(self):
        central_widget = QWidget()
        self.setCentralWidget(central_widget)
        
        main_h_layout = QHBoxLayout(central_widget)
        main_h_layout.setContentsMargins(20, 20, 20, 20)
        main_h_layout.setSpacing(20)
        
        left_layout = QVBoxLayout()
        left_layout.setSpacing(15)

        # ---------------- Title & Serial Panel ----------------
        top_layout = QHBoxLayout()
        
        title_label = QLabel("HT Config Tool")
        title_label.setStyleSheet("color: #4CAF50; font-size: 32px;")
        
        serial_layout = QHBoxLayout()
        self.port_combo = QComboBox()
        self.refresh_ports()
        
        self.baud_combo = QComboBox()
        for b in ["9600", "19200", "38400", "57600", "115200", "230400"]:
            self.baud_combo.addItem(b)
        self.baud_combo.setCurrentText("115200")
        
        btn_refresh_ports = QPushButton("포트 새로고침")
        btn_refresh_ports.clicked.connect(self.refresh_ports)
        
        self.btn_connect = QPushButton("연결")
        self.btn_connect.clicked.connect(self.toggle_connection)
        
        self.status_label = QLabel("상태: 연결 끊김")
        self.status_label.setStyleSheet("color: #f44336; font-weight: bold;")
        
        serial_layout.addWidget(QLabel("포트:"))
        serial_layout.addWidget(self.port_combo)
        serial_layout.addWidget(btn_refresh_ports)
        serial_layout.addWidget(QLabel("속도:"))
        serial_layout.addWidget(self.baud_combo)
        serial_layout.addWidget(self.btn_connect)
        serial_layout.addWidget(self.status_label)
        
        top_layout.addWidget(title_label)
        top_layout.addStretch()
        top_layout.addLayout(serial_layout)
        
        left_layout.addLayout(top_layout)
        
        # ---------------- Registers Grid (8x2) ----------------
        grid_layout = QGridLayout()
        grid_layout.setHorizontalSpacing(30)
        grid_layout.setVerticalSpacing(15)

        validator = QIntValidator(0, 9999, self)
        
        half_len = (len(REGISTERS) + 1) // 2

        for i, reg in enumerate(REGISTERS):
            row = i % half_len
            col_base = (i // half_len) * 3
            
            label_text = f"<span style='color: #8a8a8a; font-size: 18px;'>REGW {reg['addr']}</span> &nbsp;&nbsp; <span style='color: #ffffff; font-size: 24px; font-weight: bold;'>{reg['name']}</span>"
            label = QLabel(label_text)
            label.setTextFormat(Qt.RichText)
            label.setToolTip(reg['desc'])
            label.setAlignment(Qt.AlignLeft | Qt.AlignVCenter)
            
            line_edit = QLineEdit()
            line_edit.setValidator(validator)
            line_edit.setText(str(reg['default']))  # 기본값 세팅
            line_edit.setToolTip(reg['desc'])
            line_edit.setMinimumWidth(100)
            line_edit.setMaximumWidth(120)
            line_edit.setAlignment(Qt.AlignCenter)
            
            btn_single_send = QPushButton("SEND")
            btn_single_send.setObjectName("sendBtn")
            btn_single_send.setCursor(Qt.PointingHandCursor)
            # Use lambda with default argument to capture the loop variable properly
            btn_single_send.clicked.connect(lambda checked, a=reg['addr']: self.send_single(a))
            
            grid_layout.addWidget(label, row, col_base)
            grid_layout.addWidget(line_edit, row, col_base + 1)
            grid_layout.addWidget(btn_single_send, row, col_base + 2)
            
            self.inputs[reg['addr']] = line_edit

        grid_layout.setColumnStretch(1, 1)
        grid_layout.setColumnStretch(4, 1)

        # 빈 공간(좌측 하단)에 버전 라벨 추가
        version_label = QLabel("HT Config v0.1")
        version_label.setStyleSheet("color: #8a8a8a; font-size: 18px; font-weight: bold; font-style: italic;")
        version_label.setAlignment(Qt.AlignLeft | Qt.AlignVCenter)
        grid_layout.addWidget(version_label, half_len, 0, 1, 3)

        left_layout.addLayout(grid_layout)
        
        # ---------------- Buttons ----------------
        btn_layout_pc = QHBoxLayout()
        btn_layout_pc.setSpacing(15)
        
        btn_save = QPushButton("SAVE (PC)")
        btn_save.setObjectName("saveBtn")
        btn_save.clicked.connect(self.save_config)
        
        btn_export = QPushButton("다운로드용 TXT 출력 (저장)")
        btn_export.clicked.connect(self.export_txt)
        
        btn_layout_pc.addStretch()
        btn_layout_pc.addWidget(QLabel("💻 PC 로컬 파일 작업 :"))
        btn_layout_pc.addWidget(btn_save)
        btn_layout_pc.addWidget(btn_export)

        btn_layout_uart = QHBoxLayout()
        btn_layout_uart.setSpacing(15)
        
        self.btn_save_uart = QPushButton("SAVE (UART)")
        self.btn_save_uart.setStyleSheet("background-color: #FF9800; padding: 20px 20px; font-size: 20px; border-radius: 10px; font-weight: bold; color: white;")
        self.btn_save_uart.clicked.connect(self.send_save_cmd)
        self.btn_save_uart.setEnabled(False)

        self.btn_read = QPushButton("READ (설정 불러오기)")
        self.btn_read.setStyleSheet("background-color: #9C27B0; padding: 20px 20px; font-size: 20px; border-radius: 10px; font-weight: bold; color: white;") # 보라색
        self.btn_read.clicked.connect(self.send_read_cmd)
        self.btn_read.setEnabled(False)

        self.btn_send_all = QPushButton("MULTI DOWNLOAD")
        self.btn_send_all.setStyleSheet("background-color: #E91E63; padding: 20px 20px; font-size: 20px; border-radius: 10px; font-weight: bold; color: white;") 
        self.btn_send_all.clicked.connect(self.send_all_uart)
        self.btn_send_all.setEnabled(False) 

        btn_layout_uart.addStretch()
        btn_layout_uart.addWidget(QLabel("🔌 UART 기기 전송 제어 :"))
        btn_layout_uart.addWidget(self.btn_save_uart)
        btn_layout_uart.addWidget(self.btn_read)
        btn_layout_uart.addWidget(self.btn_send_all)

        left_layout.addLayout(btn_layout_pc)
        left_layout.addLayout(btn_layout_uart)
        
        # ---------------- Terminal (우측) ----------------
        right_layout = QVBoxLayout()
        
        term_label_layout = QHBoxLayout()
        term_label = QLabel("UART 수신 터미널 (Receive Log)")
        btn_clear_term = QPushButton("터미널 지우기")
        btn_clear_term.setObjectName("saveBtn")
        btn_clear_term.clicked.connect(self.clear_terminal)
        term_label_layout.addWidget(term_label)
        term_label_layout.addStretch()
        term_label_layout.addWidget(btn_clear_term)
        
        right_layout.addLayout(term_label_layout)
        
        self.terminal = QPlainTextEdit()
        self.terminal.setReadOnly(True)
        # 터미널 높이 제한을 없애고 전체 세로 공간을 쓰도록 함
        right_layout.addWidget(self.terminal)

        # 좌측(폼+버튼)과 우측(터미널)을 비율로 분할 (예: 2 대 1)
        main_h_layout.addLayout(left_layout, stretch=2)
        main_h_layout.addLayout(right_layout, stretch=1)

    def refresh_ports(self):
        self.port_combo.clear()
        ports = serial.tools.list_ports.comports()
        for port in ports:
            display_text = f"{port.device} - {port.description}"
            self.port_combo.addItem(display_text, port.device)

    def toggle_connection(self):
        if self.serial_port and self.serial_port.is_open:
            # 연결 해제
            if self.receiver_thread:
                self.receiver_thread.stop()
            self.serial_port.close()
            self.btn_connect.setText("연결")
            self.status_label.setText("상태: 연결 끊김")
            self.status_label.setStyleSheet("color: #f44336; font-weight: bold;")
            self.btn_send_all.setEnabled(False)
            self.btn_save_uart.setEnabled(False)
            self.btn_read.setEnabled(False)
            self.append_terminal("[System] 시리얼 포트 연결이 해제되었습니다.\n")
        else:
            # 연결 시도
            port = self.port_combo.currentData()
            baud = self.baud_combo.currentText()
            if not port:
                QMessageBox.warning(self, "경고", "선택된 COM 포트가 없습니다.")
                return
            try:
                self.serial_port = serial.Serial(port, int(baud), timeout=1)
                self.btn_connect.setText("해제")
                self.status_label.setText(f"상태: 연결됨 ({port})")
                self.status_label.setStyleSheet("color: #4CAF50; font-weight: bold;")
                self.btn_send_all.setEnabled(True)
                self.btn_save_uart.setEnabled(True)
                self.btn_read.setEnabled(True)
                
                self.receiver_thread = SerialReceiver(self.serial_port)
                self.receiver_thread.data_received.connect(self.append_terminal)
                self.receiver_thread.line_received.connect(self.parse_line)
                self.receiver_thread.start()
                
                self.append_terminal(f"[System] {port} ({baud} bps) 포트에 성공적으로 연결되었습니다.\n")
            except Exception as e:
                QMessageBox.critical(self, "연결 실패", f"포트 연결에 실패했습니다.\n{e}")

    def append_terminal(self, text):
        self.terminal.moveCursor(QTextCursor.End)
        self.terminal.insertPlainText(text)
        self.terminal.moveCursor(QTextCursor.End)

    def parse_line(self, line):
        if not self.is_reading:
            return
            
        # [10] INIT_TIME : 1.0 sec 형태의 텍스트 파싱
        match = re.search(r'\[(\d+)\]\s+[^:]+:\s*([0-9.]+)', line)
        if match:
            addr = int(match.group(1))
            val_str = match.group(2)
            if addr in self.inputs:
                if '.' in val_str:
                    val = int(float(val_str) * 10) # 1.0 sec -> 10 변환
                else:
                    val = int(val_str)
                self.inputs[addr].setText(str(val))
                self.inputs[addr].setStyleSheet("background-color: #388E3C; color: white;") # 시각적 피드백
                QTimer.singleShot(1000, lambda a=addr: self.reset_input_style(a))

    def reset_input_style(self, addr):
        if addr in self.inputs:
            self.inputs[addr].setStyleSheet("")

    def clear_terminal(self):
        self.terminal.clear()

    def get_cmd_string(self, addr, val_str):
        val_int = int(val_str)
        return f"REGW{addr:02d}{val_int:04d}"

    def send_single(self, addr):
        if not (self.serial_port and self.serial_port.is_open):
            QMessageBox.warning(self, "경고", "먼저 COM 포트를 연결해주세요.")
            return
            
        line_edit = self.inputs[addr]
        val_str = line_edit.text().strip()
        if not val_str:
            QMessageBox.warning(self, "경고", "값을 입력해주세요.")
            return
            
        cmd = self.get_cmd_string(addr, val_str)
        try:
            self.serial_port.write(cmd.encode('utf-8'))
            self.append_terminal(f"[TX] {cmd}\n")
        except Exception as e:
            QMessageBox.critical(self, "오류", f"데이터 전송 중 오류 발생:\n{e}")

    def send_all_uart(self):
        if not (self.serial_port and self.serial_port.is_open):
            QMessageBox.warning(self, "경고", "먼저 COM 포트를 연결해주세요.")
            return
            
        # 유효성 검사
        for addr, line_edit in self.inputs.items():
            if not line_edit.text().strip():
                QMessageBox.warning(self, "입력 오류", f"REGW {addr} 값이 비어 있습니다.")
                line_edit.setFocus()
                return
                
        try:
            cmd_count = len(REGISTERS)
            full_text = f"MUDOWN{cmd_count:03d}\r\n"
            
            for reg in REGISTERS:
                addr = reg['addr']
                cmd = self.get_cmd_string(addr, self.inputs[addr].text().strip())
                full_text += f"{cmd}\r\n"
                
            self.append_terminal(f"[System] MULTI DOWNLOAD 시작... (전체 텍스트 일괄 전송)\n")
            self.serial_port.write(full_text.encode('utf-8'))
            
            self.save_config(show_msg=False)
            QMessageBox.information(self, "전송 완료", "전체 데이터 전송이 완료되었습니다.")
        except Exception as e:
            QMessageBox.critical(self, "오류", f"전체 데이터 전송 중 오류 발생:\n{e}")

    def send_save_cmd(self):
        if not (self.serial_port and self.serial_port.is_open):
            QMessageBox.warning(self, "경고", "먼저 COM 포트를 연결해주세요.")
            return
            
        try:
            cmd = "SAVE"
            self.serial_port.write(cmd.encode('utf-8'))
            self.append_terminal(f"[TX] {cmd}\n")
            QMessageBox.information(self, "SAVE 전송 완료", "기기로 SAVE 명령이 전송되었습니다.")
        except Exception as e:
            QMessageBox.critical(self, "오류", f"SAVE 명령 전송 중 오류 발생:\n{e}")

    def send_read_cmd(self):
        if not (self.serial_port and self.serial_port.is_open):
            QMessageBox.warning(self, "경고", "먼저 COM 포트를 연결해주세요.")
            return
            
        try:
            cmd = "REGR"
            self.serial_port.write(cmd.encode('utf-8'))
            self.append_terminal(f"[TX] {cmd}\n")
            self.is_reading = True
            QTimer.singleShot(2000, self.stop_reading) # 2초 동안만 파싱 허용
        except Exception as e:
            QMessageBox.critical(self, "오류", f"READ 명령 전송 중 오류 발생:\n{e}")
            
    def stop_reading(self):
        self.is_reading = False

    def save_config(self, show_msg=True):
        data = {}
        for addr, line_edit in self.inputs.items():
            data[str(addr)] = line_edit.text().strip()
            
        try:
            with open(self.config_file, 'w', encoding='utf-8') as f:
                json.dump(data, f, ensure_ascii=False, indent=4)
            if show_msg:
                QMessageBox.information(self, "저장 완료", "설정값이 성공적으로 저장되었습니다.")
        except Exception as e:
            if show_msg:
                QMessageBox.critical(self, "저장 오류", f"설정 저장 중 오류가 발생했습니다.\n{e}")

    def load_config(self):
        if os.path.exists(self.config_file):
            try:
                with open(self.config_file, 'r', encoding='utf-8') as f:
                    data = json.load(f)
                for addr, line_edit in self.inputs.items():
                    val = data.get(str(addr))
                    if val is not None:
                        line_edit.setText(val)
            except Exception as e:
                print(f"설정 불러오기 실패: {e}")

    def export_txt(self):
        for addr, line_edit in self.inputs.items():
            if not line_edit.text().strip():
                QMessageBox.warning(self, "입력 오류", f"REGW {addr} 값이 비어 있습니다.")
                line_edit.setFocus()
                return
                
        options = QFileDialog.Options()
        file_path, _ = QFileDialog.getSaveFileName(self, "TXT 파일 저장", "HT_Download.txt", "Text Files (*.txt);;All Files (*)", options=options)
        
        if file_path:
            try:
                with open(file_path, 'w', encoding='utf-8') as f:
                    cmd_count = len(REGISTERS)
                    f.write(f"MUDOWN{cmd_count:03d}\n")
                    
                    for reg in REGISTERS:
                        cmd = self.get_cmd_string(reg['addr'], self.inputs[reg['addr']].text().strip())
                        f.write(cmd + "\n")
                        
                self.save_config(show_msg=False)
                QMessageBox.information(self, "출력 완료", f"파일이 성공적으로 생성되었습니다.\n{file_path}")
            except Exception as e:
                QMessageBox.critical(self, "출력 오류", f"파일 생성 중 오류가 발생했습니다.\n{e}")
                
    def closeEvent(self, event):
        if self.serial_port and self.serial_port.is_open:
            if self.receiver_thread:
                self.receiver_thread.stop()
            self.serial_port.close()
        event.accept()

if __name__ == '__main__':
    app = QApplication(sys.argv)
    app.setStyle('Fusion')
    window = HTConfigTool()
    window.show()
    sys.exit(app.exec_())
