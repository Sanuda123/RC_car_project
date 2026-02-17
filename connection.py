import asyncio
from bleak import BleakClient, BleakScanner

CHAR_UUID = "abcdef01-1234-5678-1234-56789abcdef0"

async def main():
    print("Scanning for NanoLED...")
    devices = await BleakScanner.discover()

    address = None
    for d in devices:
        if d.name and "NanoLED" in d.name:
            address = d.address
            break

    if not address:
        print("NanoLED not found!")
        return

    async with BleakClient(address) as client:
        print("Connected!")

        while True:
            cmd = input("Type ON or OFF (or quit): ").strip().upper()

            if cmd == "QUIT":
                break

            if cmd in ["ON", "OFF"]:
                await client.write_gatt_char(CHAR_UUID, cmd.encode())
                print(f"Sent: {cmd}")
            else:
                print("Invalid command")

asyncio.run(main())
