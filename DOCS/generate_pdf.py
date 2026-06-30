import os
from fpdf import FPDF

class PDF(FPDF):
    def header(self):
        self.set_font('Malgun', '', 12)
        self.set_text_color(150, 150, 150)
        self.cell(0, 10, '정전용량 측정 원리 기술 발표', 0, 1, 'R')
        self.ln(10)

    def footer(self):
        self.set_y(-15)
        self.set_font('Malgun', '', 8)
        self.set_text_color(128)
        self.cell(0, 10, 'Page ' + str(self.page_no()), 0, 0, 'C')

def create_pdf():
    pdf = PDF('L', 'mm', 'A4') # Landscape
    pdf.add_font('Malgun', '', 'C:/Windows/Fonts/malgun.ttf', uni=True)
    pdf.set_auto_page_break(auto=True, margin=15)
    
    # Slide 1
    pdf.add_page()
    pdf.set_font('Malgun', '', 24)
    pdf.set_text_color(0, 51, 153)
    pdf.cell(0, 40, '', 0, 1)
    pdf.cell(0, 20, '정전용량(Capacitance) 측정 시스템 기술 발표', 0, 1, 'C')
    pdf.set_font('Malgun', '', 16)
    pdf.set_text_color(100, 100, 100)
    pdf.cell(0, 15, 'RC 시정수와 MCU 하드웨어 연동 기반 측정 로직', 0, 1, 'C')
    
    # Slide 2
    pdf.add_page()
    pdf.set_font('Malgun', '', 20)
    pdf.set_text_color(0, 0, 0)
    pdf.cell(0, 20, '1. 시스템 개요', 0, 1, 'L')
    pdf.set_font('Malgun', '', 14)
    text2 = """
- 핵심 원리: 캐패시터가 충전되는 데 걸리는 '시간(Time)'을 측정하여 역으로 캐패시턴스를 산출합니다.

- 주요 장점:
  1) 소프트웨어 딜레이 없이 하드웨어(Timer & Comparator) 직접 연동으로 오차를 최소화합니다.
  2) 터치나 물체 접근 시 미세한 용량 변화를 즉각적으로 감지합니다.

- 사용 핵심 기술: 
  STM32G4 내부 아날로그 비교기(COMP1) 및 고해상도 타이머(TIM3, TIM4)
    """
    pdf.multi_cell(0, 10, text2)

    # Slide 3
    pdf.add_page()
    pdf.set_font('Malgun', '', 20)
    pdf.set_text_color(0, 0, 0)
    pdf.cell(0, 20, '2. 하드웨어 동작 아키텍처 (신호 흐름)', 0, 1, 'L')
    pdf.set_font('Malgun', '', 14)
    text3 = """
[ TIM4 (10ms 주기 구형파) ]  ==> 트리거 ==>  [ PB7 (DETECT 핀) ]
                                    |
                            (하드웨어 동기화 리셋)
                                    v
                            [ TIM3 초정밀 타이머 ]

[ PB7 (DETECT 핀) ] ==> 전류 공급 ==> [ 100kΩ 저항 ] ==> [ MUX ] ==> [ 센서 캐패시터 ]
                                                                       |
                                                                  (전압 상승)
                                                                       v
                                        [ COMP1 비교기 ] <====== (기준 전압 도달 확인)
                                              |
                                     (인터럽트 발생 및 시간 캡처)
                                              v
                                        [ TIM3 카운트 확인 ]
    """
    pdf.multi_cell(0, 8, text3)

    # Slide 4
    pdf.add_page()
    pdf.set_font('Malgun', '', 20)
    pdf.cell(0, 20, '3. 측정의 핵심 원리 (RC 충전 곡선)', 0, 1, 'L')
    pdf.set_font('Malgun', '', 14)
    text4 = """
- 왜 전압이 아닌 '시간'을 측정하는가?
  : 캐패시턴스(C)가 증가하면 센서가 전하를 더 많이 담을 수 있어 충전 속도가 느려집니다.

- 충전 전압 공식: V(t) = V * (1 - e^(-t/RC))

- 즉, 고정된 저항(100kΩ) 환경에서 충전 시간(t)은 캐패시턴스(C)에 완벽히 비례합니다. (t ∝ R * C)
  시간을 측정하면 바로 캐패시턴스를 알 수 있습니다.
    """
    pdf.multi_cell(0, 10, text4)

    # Slide 5
    pdf.add_page()
    pdf.set_font('Malgun', '', 20)
    pdf.cell(0, 20, '4. 전압-시간 파형 분석', 0, 1, 'L')
    pdf.set_font('Malgun', '', 14)
    text5 = """
- 파형 동작 순서:
  1) PB7 핀 High 출력 (충전 시작)
  2) 동시에 TIM3 카운터 0으로 리셋 후 시작
  3) 센서 전압(CAPP)이 서서히 상승
  4) 센서 전압이 기준 전압(3/4 VREF)을 돌파하는 순간 COMP1 인터럽트 발생!
  5) 해당 순간의 TIM3 카운트 값을 읽음 -> 이 값이 용량(C)에 비례함
  6) PB7 핀 Low 출력 (방전)

* 용량이 커졌을 때의 변화:
  충전 곡선이 완만해지므로, 기준선 도달 시간이 길어집니다. 
  즉, TIM3 카운트 값이 증가하여 상태 변화를 감지합니다.
    """
    pdf.multi_cell(0, 10, text5)

    # Slide 6
    pdf.add_page()
    pdf.set_font('Malgun', '', 20)
    pdf.cell(0, 20, '5. 소프트웨어 필터링 및 데이터 처리', 0, 1, 'L')
    pdf.set_font('Malgun', '', 14)
    text6 = """
- 안정성을 극대화하는 Cut-off 알고리즘 도입

  * 20회 연속 샘플링: 단발성 오차를 막기 위해 20번의 측정 데이터를 수집합니다.
  
  * 극단값 제거 (Cut-off): 노이즈로 인해 크게 튀거나 낮게 나온 상/하위 극단값을 과감히 버립니다.
  
  * 평균 산출: 살아남은 신뢰도 높은 데이터들의 평균을 내어 최종 캐패시턴스 값(capAvg)으로 확정합니다.
  
  * 고속 멀티플렉싱: 한 채널 측정이 완료되면 즉시 MUX를 스위칭하여 채널 0과 1을 번갈아가며 측정합니다.
    """
    pdf.multi_cell(0, 10, text6)

    output_path = 'c:/PROJECT/DFG/HT/HTv3.4/DOCS/Capacitance_Measurement_PPT.pdf'
    pdf.output(output_path)
    print("PDF successfully generated at:", output_path)

if __name__ == '__main__':
    create_pdf()
