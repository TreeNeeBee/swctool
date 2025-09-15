FROM alpine:3.14

LABEL maintainer="ddkv587 <ddkv587@gmail.com>"

ARG USERNAME=swctool
ARG USER_UID=1000
ARG USER_GID=1000

RUN addgroup -g $USER_GID $USERNAME \
        && adduser -D -u $USER_UID -G $USERNAME $USERNAME

COPY swctool /bin

RUN chmod +x /bin/swctool

WORKDIR /root
USER $USERNAME

ENTRYPOINT ["/bin/swctool"]
