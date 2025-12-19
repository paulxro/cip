from fastapi import FastAPI, status, HTTPException
from exceptions import HTTP_API_KEY_INVALID, \
    HTTP_LIBRARY_NOT_FOUND, HTTP_FILE_NOT_FOUND
from helpers import authenticate_key, get_s3_object, \
    get_s3_object_prefix, parse_file
import base64


app = FastAPI()

@app.get("/libs/{lib_name}", status_code=status.HTTP_200_OK)
def read_lib(lib_name: str, key = None):
    if not authenticate_key(key):
        raise HTTP_API_KEY_INVALID

    try:
        files_raw_data = get_s3_object_prefix(lib_name)
    except Exception as e:
        raise HTTP_LIBRARY_NOT_FOUND(e)

    filenames = [
        file["Key"].removeprefix(f'{lib_name}/') \
        for file in files_raw_data
    ]

    files = []

    for filename in filenames:
        try:
            file_content = get_s3_object(lib_name, filename)
        except Exception as e:
            raise HTTP_FILE_NOT_FOUND(e)

        if '.jpg' in filename or '.png' in filename:
            file_content = base64.b64encode(
                file_content
            ).decode('utf-8')
        else:
            file_content = file_content.decode('utf-8')

        parsed_file = parse_file(filename, file_content)
        if not parsed_file:
            continue

        files.append(parsed_file)

    return {
        "lib_name": lib_name,
        "file_count": len(files),
        "files": files
    }


@app.get("/libs/{lib_name}/{filename}", status_code=status.HTTP_200_OK)
def read_file(lib_name: str, filename: str, key = None):
    if not authenticate_key(key):
        raise HTTP_API_KEY_INVALID

    try:
        file_content = get_s3_object(lib_name, filename) \
            .decode('utf-8')
    except Exception as e:
        raise HTTP_FILE_NOT_FOUND(e)
    
    parsed_file = parse_file(filename, file_content)

    if not parsed_file:
        raise HTTP_FILE_NOT_FOUND("File is a folder or empty")
    
    return parsed_file
