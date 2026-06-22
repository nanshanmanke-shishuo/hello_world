#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Z20K148MS 安全模式 + backdoor 密钥 HEX 生成器
生成只包含 IFR 配置数据的 Intel HEX 文件，不会覆盖 PFlash 应用程序。

用法:
    python generate_security_hex.py
    python generate_security_hex.py --key 0x11223344 0x55667788 0x99AABBCC 0xDDEEFF00
"""

import sys
import struct
import argparse


def calc_checksum(record: bytes) -> int:
    """计算 Intel HEX 记录校验和（补码和的低字节）"""
    s = sum(record) & 0xFF
    return (-s) & 0xFF


def make_record(data: bytes, addr: int, rec_type: int = 0x00) -> str:
    """生成一条 Intel HEX 记录字符串"""
    record = struct.pack('>BHB', len(data), addr, rec_type) + data
    checksum = calc_checksum(record)
    return ':' + record.hex().upper() + f'{checksum:02X}'


def make_ext_linear_addr(addr32: int) -> str:
    """生成扩展线性地址记录（类型 0x04）"""
    high = (addr32 >> 16) & 0xFFFF
    data = struct.pack('>H', high)
    return make_record(data, 0x0000, 0x04)


def make_data_records(base_addr: int, data: bytes) -> list:
    """将数据拆分成多条 HEX 数据记录（每行最多 16 字节）"""
    records = []
    offset = 0
    while offset < len(data):
        chunk = data[offset:offset + 16]
        records.append(make_record(chunk, (base_addr + offset) & 0xFFFF))
        offset += len(chunk)
    return records


def generate_hex(key_words: list, output_path: str):
    """
    生成安全模式 HEX 文件。

    IFR 布局（基于文档 AN-MEM-004）：
        0x0220_0000  [4 bytes]  安全模式标志: 0xF5EC (小端 -> EC F5 00 00)
        0x0220_0010  [16 bytes] backdoor 密钥 [Key0~Key3] (小端，LSB 对齐)
    """
    # 安全模式标志: 0x0000F5EC 小端存储
    security_flag = struct.pack('<I', 0x0000F5EC)

    # backdoor 密钥 4 个 word，每个小端存储，按地址从低到高排列
    backdoor_key = b''.join(struct.pack('<I', w) for w in key_words)

    # 拼接 IFR 数据: 从 0x0220_0000 开始，0x0010 偏移放密钥
    ifr_data = security_flag + b'\x00' * 12 + backdoor_key  # 总长度 0x20 (32 bytes)

    lines = []
    # 扩展线性地址: 0x0220
    lines.append(make_ext_linear_addr(0x02200000))
    # 数据记录
    lines.extend(make_data_records(0x0000, ifr_data))
    # 结束记录
    lines.append(':00000001FF')

    with open(output_path, 'w', newline='') as f:
        f.write('\n'.join(lines) + '\n')

    print(f"[OK] HEX 文件已生成: {output_path}")
    print(f"     IFR 基地址: 0x02200000")
    print(f"     安全模式标志: 0xF5EC 写入 0x02200000")
    print(f"     backdoor 密钥 (小端 LSB):")
    for i, w in enumerate(key_words):
        print(f"       Key[{i*32:>3}:{i*32+31:>3}] = 0x{w:08X} -> 写入 0x022000{0x10+i*4:02X}")
    print(f"\n[提醒] 烧录时请选择 'Erase affected sectors' 或 'Do not erase'，")
    print(f"       切勿选择 'Erase entire chip'，否则会覆盖 PFlash 中的应用程序。")


def main():
    parser = argparse.ArgumentParser(
        description='生成 Z20K148MS 安全模式 + backdoor 密钥的 Intel HEX 文件'
    )
    parser.add_argument(
        '--key', nargs=4, type=lambda x: int(x, 0),
        default=[0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00],
        help='128-bit backdoor 密钥，4 个 32-bit word（默认: 0x11223344 0x55667788 0x99AABBCC 0xDDEEFF00）'
    )
    parser.add_argument(
        '-o', '--output', default='security_mode.hex',
        help='输出文件名（默认: security_mode.hex）'
    )
    args = parser.parse_args()

    generate_hex(args.key, args.output)


if __name__ == '__main__':
    main()
