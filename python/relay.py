import asyncio

from websockets.asyncio.client import connect
from websockets.asyncio.server import serve
from websockets.exceptions import ConnectionClosed

deribit_url = 'wss://www.deribit.com/ws/api/v2'
port = 9100


async def forward(sender, receiver):
    try:
        async for message in sender:
            await receiver.send(message)
    except ConnectionClosed:
        pass


async def handle(client):
    print('relay: client connected', flush=True)
    async with connect(deribit_url) as deribit:
        to_deribit = asyncio.create_task(forward(client, deribit))
        await forward(deribit, client)
        to_deribit.cancel()
    print('relay: client disconnected', flush=True)


async def main():
    async with serve(handle, '127.0.0.1', port):
        print('relay: ws://127.0.0.1:' + str(port), flush=True)
        await asyncio.Future()


if __name__ == '__main__':
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
