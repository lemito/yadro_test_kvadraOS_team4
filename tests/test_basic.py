import json


async def test_media_files_returns_json(service_client):
    response = await service_client.get('/media_files')
    assert response.status == 200
    assert response.headers['Content-Type'] == 'application/json'
    data = json.loads(response.text)
    assert 'audio' in data
    assert 'video' in data
    assert 'images' in data
    assert isinstance(data['audio'], list)
    assert isinstance(data['video'], list)
    assert isinstance(data['images'], list)
