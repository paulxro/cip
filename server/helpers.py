import boto3
import dotenv
import os


dotenv.load_dotenv()


s3 = boto3.client(
    's3',
    aws_access_key_id=os.environ["AWS_ACCESS_KEY"],
    aws_secret_access_key=os.environ["AWS_SECRET_KEY"],
)
BUCKET_NAME: str = os.environ["BUCKET_NAME"]


def authenticate_key(key: str) -> bool:
    if not key:
        return False

    valid_keys = {"abcd1234"}

    if key not in valid_keys:
        return False

    return True
    

def get_s3_object(folder: str, file: str) -> bytes:
    sep = '' if folder == '' else '/'
    response = s3.get_object(Bucket=BUCKET_NAME, Key=f'{folder}{sep}{file}')
    return response['Body'].read()


def get_s3_object_prefix(prefix: str) -> bytes:
    response = s3.list_objects_v2(Bucket=BUCKET_NAME, Prefix=prefix)
    return response['Contents'][1:]


def file_path_is_folder(file_path: str) -> bool:
    return file_path.endswith('/')


def parse_file(file_path: str, file_content: str) -> dict:
    if not file_path or not file_content:
        return {}
    if file_path_is_folder(file_path):
        return {}

    return {
        "name": file_path,
        "len": len(file_content),
        "content": file_content
    }
    
